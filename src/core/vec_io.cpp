
#include "vector/core/vec_io.hpp"
#include <bit>  
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <limits>
#include <vector>

namespace vdb {

namespace {

    constexpr std::array<unsigned char, 8> MAGIC = {
        'V', 'E', 'C', 'T', 'R', '0', '0', '1'
    };

    constexpr std::uint32_t VERSION = 1;
    constexpr std::uint32_t FLOAT32 = 1;
    constexpr std::uint64_t HEADER_SIZE = 28;

    std::uint32_t decode_u32(const unsigned char* bytes) {

        return static_cast<std::uint32_t>(bytes[0])
            | (static_cast<std::uint32_t>(bytes[1]) << 8)
            | (static_cast<std::uint32_t>(bytes[2]) << 16)
            | (static_cast<std::uint32_t>(bytes[3]) << 24);
    }

    std::uint64_t decode_u64(const unsigned char* bytes) {

        std::uint64_t value = 0;

        for (int i = 0; i < 8; ++i) {
            value |= static_cast<std::uint64_t>(bytes[i]) << (i * 8);
        }

        return value;
    }

    bool read_exact(
        std::ifstream& file,
        unsigned char* buffer,
        std::size_t size
    ) {
        file.read(reinterpret_cast<char*>(buffer),
                  static_cast<std::streamsize>(size));

        return static_cast<bool>(file);
    }

}

bool import_vec(
    const std::string& filepath,
    collection& target,
    std::string& error
) {

    error.clear();

    std::ifstream file(filepath, std::ios::binary);

    if (!file.is_open()) {
        error = "Could not open VECTOR file.";
        return false;
    }

    // ------------------------------------------
    // 1. Read and validate header
    // ------------------------------------------

    std::array<unsigned char, 28> header{};

    if (!read_exact(file, header.data(), header.size())) {
        error = "Incomplete VECTOR header.";
        return false;
    }

    for (std::size_t i = 0; i < MAGIC.size(); ++i) {
        if (header[i] != MAGIC[i]) {
            error = "Invalid VECTOR file identifier.";
            return false;
        }
    }

    const std::uint32_t version = decode_u32(header.data() + 8);
    const std::uint32_t dimensions = decode_u32(header.data() + 12);
    const std::uint64_t records = decode_u64(header.data() + 16);
    const std::uint32_t dtype = decode_u32(header.data() + 24);

    if (version != VERSION) {
        error = "Unsupported VECTOR file version.";
        return false;
    }

    if (dimensions == 0 || records == 0) {
        error = "Invalid dimensions or record count.";
        return false;
    }

    if (dtype != FLOAT32) {
        error = "Unsupported VECTOR data type.";
        return false;
    }

    if (dimensions != target.get_dimension()) {
        error = "File dimensions do not match collection dimensions.";
        return false;
    }

    // ------------------------------------------
    // 2. Validate expected file size
    // ------------------------------------------

    constexpr std::uint64_t FLOAT_SIZE = sizeof(float);

    if (records >
        (std::numeric_limits<std::uint64_t>::max() - HEADER_SIZE)
        / (static_cast<std::uint64_t>(dimensions) * FLOAT_SIZE)) {

        error = "VECTOR file size calculation overflow.";
        return false;
    }

    const std::uint64_t expected_size =
        HEADER_SIZE +
        records * dimensions * FLOAT_SIZE;

    file.seekg(0, std::ios::end);

    const std::streampos actual_position = file.tellg();

    if (actual_position < 0) {
        error = "Could not determine VECTOR file size.";
        return false;
    }

    const auto actual_size =
        static_cast<std::uint64_t>(actual_position);

    if (actual_size != expected_size) {
        error = "VECTOR file size does not match its header.";
        return false;
    }

    // Ensure record count fits the collection's indexing type.
    if (records > std::numeric_limits<std::size_t>::max()) {
        error = "Too many records for this system.";
        return false;
    }

    // ------------------------------------------
    // 3. Read vector payload
    // ------------------------------------------

    file.seekg(static_cast<std::streamoff>(HEADER_SIZE),
               std::ios::beg);

    const std::uint64_t total_values = records * dimensions;

    if (total_values > std::numeric_limits<std::size_t>::max()) {
        error = "Vector payload is too large for this system.";
        return false;
    }

    std::vector<unsigned char> payload(
        static_cast<std::size_t>(total_values * FLOAT_SIZE)
    );

    if (!read_exact(file, payload.data(), payload.size())) {
        error = "Could not read complete vector payload.";
        return false;
    }

    // ------------------------------------------
    // 4. Validate and decode float values
    // ------------------------------------------

    std::vector<float> values;
    values.reserve(static_cast<std::size_t>(total_values));

    for (std::size_t i = 0; i < payload.size(); i += 4) {

        const std::uint32_t bits = decode_u32(payload.data() + i);

        const float value = std::bit_cast<float>(bits);

        if (!std::isfinite(value)) {
            error = "VECTOR payload contains invalid float values.";
            return false;
        }

        values.push_back(value);
    }

    // ------------------------------------------
    // 5. Insert into collection
    // ------------------------------------------

    for (std::size_t i = 0; i < static_cast<std::size_t>(records); ++i) {

        const auto start = values.begin() + i * dimensions;
        const auto end = start + dimensions;

        std::vector<float> embedding(start, end);

        if (!target.add(embedding)) {
            error = "Collection rejected an embedding during import.";
            return false;
        }
    }

    return true;
}

}
