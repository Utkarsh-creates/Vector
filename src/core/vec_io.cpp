
#include "vector/core/vec_io.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <vector>

namespace vdb {

namespace {

constexpr char MAGIC[8] = {
    'V', 'E', 'C', 'T', 'R', '0', '0', '1'
};

constexpr std::uint32_t EXPECTED_VERSION = 1;
constexpr std::uint32_t FLOAT32_TYPE = 1;
constexpr std::uint64_t HEADER_SIZE = 28;


// Read a little-endian uint32.
bool read_u32(
    std::ifstream& file,
    std::uint32_t& value
) {
    unsigned char bytes[4];

    if (!file.read(
        reinterpret_cast<char*>(bytes),
        sizeof(bytes)
    )) {
        return false;
    }

    value =
        static_cast<std::uint32_t>(bytes[0]) |
        (static_cast<std::uint32_t>(bytes[1]) << 8) |
        (static_cast<std::uint32_t>(bytes[2]) << 16) |
        (static_cast<std::uint32_t>(bytes[3]) << 24);

    return true;
}


// Read a little-endian uint64.
bool read_u64(
    std::ifstream& file,
    std::uint64_t& value
) {
    unsigned char bytes[8];

    if (!file.read(
        reinterpret_cast<char*>(bytes),
        sizeof(bytes)
    )) {
        return false;
    }

    value = 0;

    for (int i = 0; i < 8; ++i) {
        value |=
            static_cast<std::uint64_t>(bytes[i]) << (i * 8);
    }

    return true;
}


// Decode little-endian float32.
float decode_float(const unsigned char* bytes) {

    std::uint32_t bits =
        static_cast<std::uint32_t>(bytes[0]) |
        (static_cast<std::uint32_t>(bytes[1]) << 8) |
        (static_cast<std::uint32_t>(bytes[2]) << 16) |
        (static_cast<std::uint32_t>(bytes[3]) << 24);

    return std::bit_cast<float>(bits);
}

}


// --------------------------------------------------
// Import .vec
// --------------------------------------------------

bool import_vec(
    const std::string& filepath,
    collection& target,
    std::string& error
) {

    std::ifstream file(filepath, std::ios::binary);

    if (!file.is_open()) {
        error = "Could not open vector file.";
        return false;
    }

    // ----------------------------------------------
    // Validate magic
    // ----------------------------------------------

    char magic[8];

    if (!file.read(magic, sizeof(magic))) {
        error = "Could not read file magic.";
        return false;
    }

    for (int i = 0; i < 8; ++i) {
        if (magic[i] != MAGIC[i]) {
            error = "Invalid VECTOR file format.";
            return false;
        }
    }

    // ----------------------------------------------
    // Read header
    // ----------------------------------------------

    std::uint32_t version = 0;
    std::uint32_t dimensions = 0;
    std::uint64_t records = 0;
    std::uint32_t datatype = 0;

    if (!read_u32(file, version) ||
        !read_u32(file, dimensions) ||
        !read_u64(file, records) ||
        !read_u32(file, datatype)) {

        error = "Incomplete vector file header.";
        return false;
    }

    if (version != EXPECTED_VERSION) {
        error = "Unsupported VECTOR file version.";
        return false;
    }

    if (datatype != FLOAT32_TYPE) {
        error = "Unsupported vector datatype.";
        return false;
    }

    if (dimensions == 0 || records == 0) {
        error = "Invalid dimensions or record count.";
        return false;
    }

    if (dimensions != target.get_dimension()) {
        error = "Vector dimensions do not match collection dimensions.";
        return false;
    }

    // ----------------------------------------------
    // Validate file size
    // ----------------------------------------------

    const std::uint64_t max_u64 =
        std::numeric_limits<std::uint64_t>::max();

    if (records > (max_u64 - HEADER_SIZE) /
                  (static_cast<std::uint64_t>(dimensions) * 4)) {

        error = "Vector file size overflow.";
        return false;
    }

    const std::uint64_t expected_size =
        HEADER_SIZE +
        records * static_cast<std::uint64_t>(dimensions) * 4;

    std::error_code ec;

    const auto actual_size =
        std::filesystem::file_size(filepath, ec);

    if (ec || actual_size != expected_size) {
        error = "Vector file size does not match its header.";
        return false;
    }

    // ----------------------------------------------
    // Read and validate all vector payloads first
    // ----------------------------------------------

    std::vector<std::vector<float>> embeddings;
    embeddings.reserve(static_cast<std::size_t>(records));

    std::vector<unsigned char> buffer(
        static_cast<std::size_t>(dimensions) * 4
    );

    for (std::uint64_t i = 0; i < records; ++i) {

        if (!file.read(
            reinterpret_cast<char*>(buffer.data()),
            static_cast<std::streamsize>(buffer.size())
        )) {
            error = "Failed to read vector payload.";
            return false;
        }

        std::vector<float> embedding;
        embedding.reserve(dimensions);

        for (std::uint32_t j = 0; j < dimensions; ++j) {

            float value = decode_float(
                buffer.data() + j * 4
            );

            if (!std::isfinite(value)) {
                error = "Vector file contains invalid float values.";
                return false;
            }

            embedding.push_back(value);
        }

        embeddings.push_back(std::move(embedding));
    }

    // ----------------------------------------------
    // Insert into collection
    // ----------------------------------------------

    for (const auto& embedding : embeddings) {

        auto id = target.add(embedding);

        if (!id.has_value()) {
            error = "Failed to insert vector into collection.";
            return false;
        }
    }

    error.clear();
    return true;
}

}
