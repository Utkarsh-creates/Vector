
#include "vector/core/vec_io.hpp"

#include <algorithm>
#include <bit>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

namespace vdb {

namespace {

using json = nlohmann::json;

// --------------------------------------------------
// Common record representation
// --------------------------------------------------

struct PendingRecord {
    std::vector<float> embedding;
    std::uint64_t id = 0;
    bool has_id = false;
};


// --------------------------------------------------
// Common helpers
// --------------------------------------------------

std::string trim(const std::string& value)
{
    const auto start = value.find_first_not_of(" \t\r\n");

    if (start == std::string::npos)
        return "";

    const auto end = value.find_last_not_of(" \t\r\n");

    return value.substr(start, end - start + 1);
}


std::string lowercase(std::string value)
{
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    return value;
}


bool parse_float(const std::string& text, float& value)
{
    try {
        std::size_t parsed = 0;

        value = std::stof(text, &parsed);

        return parsed == text.size() &&
               std::isfinite(value);
    }
    catch (...) {
        return false;
    }
}


bool parse_id(const std::string& text, std::uint64_t& id)
{
    try {
        if (text.empty() || text[0] == '-')
            return false;

        std::size_t parsed = 0;

        id = std::stoull(text, &parsed);

        return parsed == text.size();
    }
    catch (...) {
        return false;
    }
}


// Decode a little-endian float32.
float decode_float32_le(const unsigned char* bytes)
{
    const std::uint32_t bits =
        static_cast<std::uint32_t>(bytes[0]) |
        (static_cast<std::uint32_t>(bytes[1]) << 8) |
        (static_cast<std::uint32_t>(bytes[2]) << 16) |
        (static_cast<std::uint32_t>(bytes[3]) << 24);

    return std::bit_cast<float>(bits);
}


// --------------------------------------------------
// CSV parser
// --------------------------------------------------

bool parse_csv_line(
    const std::string& line,
    std::vector<std::string>& fields
)
{
    fields.clear();

    std::string field;
    bool inside_quotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];

        if (c == '"') {
            if (inside_quotes &&
                i + 1 < line.size() &&
                line[i + 1] == '"') {

                field += '"';
                ++i;
            }
            else {
                inside_quotes = !inside_quotes;
            }
        }
        else if (c == ',' && !inside_quotes) {
            fields.push_back(trim(field));
            field.clear();
        }
        else {
            field += c;
        }
    }

    if (inside_quotes)
        return false;

    fields.push_back(trim(field));

    return true;
}


// --------------------------------------------------
// Common insertion
// --------------------------------------------------

bool insert_records(
    const std::vector<PendingRecord>& records,
    collection& target,
    std::string& error
)
{
    // Check duplicate IDs inside the incoming file
    // and against IDs already in the collection.
    std::unordered_set<std::uint64_t> incoming_ids;

    for (const auto& record : records) {
        if (record.embedding.size() != target.get_dimension()) {
            error = "Embedding dimensions do not match collection.";
            return false;
        }

        if (record.has_id) {
            if (!incoming_ids.insert(record.id).second) {
                error = "Duplicate ID found in input file.";
                return false;
            }

            if (target.get(record.id) != nullptr) {
                error = "ID already exists in collection.";
                return false;
            }
        }
    }

    // Insert after validation.
    for (const auto& record : records) {
        bool inserted = false;

        if (record.has_id) {
            inserted = target.add(record.embedding, record.id);
        }
        else {
            inserted = target.add(record.embedding).has_value();
        }

        if (!inserted) {
            error = "Failed to insert record into collection.";
            return false;
        }
    }

    error.clear();
    return true;
}


bool read_file_bytes(
    const std::string& filepath,
    std::vector<unsigned char>& bytes,
    std::string& error
)
{
    std::ifstream file(filepath, std::ios::binary);

    if (!file.is_open()) {
        error = "Could not open input file.";
        return false;
    }

    file.seekg(0, std::ios::end);

    const auto end_position = file.tellg();

    if (end_position < 0) {
        error = "Could not determine input file size.";
        return false;
    }

    const auto file_size =
        static_cast<std::uint64_t>(end_position);

    if (file_size >
        static_cast<std::uint64_t>(
            std::numeric_limits<std::size_t>::max()
        )) {
        error = "Input file is too large.";
        return false;
    }

    bytes.resize(static_cast<std::size_t>(file_size));

    file.seekg(0, std::ios::beg);

    if (!bytes.empty() &&
        !file.read(
            reinterpret_cast<char*>(bytes.data()),
            static_cast<std::streamsize>(bytes.size())
        )) {
        error = "Failed to read input file.";
        return false;
    }

    return true;
}


// --------------------------------------------------
// JSONL helpers
// --------------------------------------------------

bool json_to_id(
    const json& value,
    std::uint64_t& id
)
{
    if (value.is_number_unsigned()) {
        id = value.get<std::uint64_t>();
        return true;
    }

    if (value.is_number_integer()) {
        const auto signed_id = value.get<std::int64_t>();

        if (signed_id < 0)
            return false;

        id = static_cast<std::uint64_t>(signed_id);
        return true;
    }

    return false;
}


// --------------------------------------------------
// NumPy helpers
// --------------------------------------------------

std::uint16_t read_u16_le(const unsigned char* bytes)
{
    return static_cast<std::uint16_t>(
        bytes[0] |
        (static_cast<std::uint16_t>(bytes[1]) << 8)
    );
}


std::uint32_t read_u32_le(const unsigned char* bytes)
{
    return
        static_cast<std::uint32_t>(bytes[0]) |
        (static_cast<std::uint32_t>(bytes[1]) << 8) |
        (static_cast<std::uint32_t>(bytes[2]) << 16) |
        (static_cast<std::uint32_t>(bytes[3]) << 24);
}


// Extract a quoted string value from a NumPy header.
// Supports the single-quoted and double-quoted forms.
bool extract_header_string(
    const std::string& header,
    const std::string& key,
    std::string& value
)
{
    const auto key_position = header.find(key);

    if (key_position == std::string::npos)
        return false;

    const auto colon = header.find(':', key_position);

    if (colon == std::string::npos)
        return false;

    const auto quote = header.find_first_of("'\"", colon + 1);

    if (quote == std::string::npos)
        return false;

    const char quote_char = header[quote];

    const auto end = header.find(quote_char, quote + 1);

    if (end == std::string::npos)
        return false;

    value = header.substr(quote + 1, end - quote - 1);

    return true;
}


bool parse_npy_shape(
    const std::string& header,
    std::uint64_t& rows,
    std::uint64_t& dimensions
)
{
    const auto shape_position = header.find("shape");

    if (shape_position == std::string::npos)
        return false;

    const auto open = header.find('(', shape_position);

    if (open == std::string::npos)
        return false;

    const auto close = header.find(')', open);

    if (close == std::string::npos)
        return false;

    const std::string shape =
        header.substr(open + 1, close - open - 1);

    // Require exactly two dimensions.
    const auto comma = shape.find(',');

    if (comma == std::string::npos)
        return false;

    if (shape.find(',', comma + 1) != std::string::npos)
        return false;

    const std::string row_text =
        trim(shape.substr(0, comma));

    const std::string dimension_text =
        trim(shape.substr(comma + 1));

    if (!parse_id(row_text, rows) ||
        !parse_id(dimension_text, dimensions)) {
        return false;
    }

    return rows > 0 && dimensions > 0;
}

} // anonymous namespace


// ==================================================
// CSV IMPORT
// ==================================================

bool import_csv(
    const std::string& filepath,
    collection& target,
    std::string& error
)
{
    std::ifstream file(filepath);

    if (!file.is_open()) {
        error = "Could not open CSV file.";
        return false;
    }

    std::string line;

    if (!std::getline(file, line)) {
        error = "CSV file is empty.";
        return false;
    }

    // Handle a UTF-8 BOM at the start of the file.
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line.erase(0, 3);
    }

    std::vector<std::string> headers;

    if (!parse_csv_line(line, headers)) {
        error = "Malformed CSV header.";
        return false;
    }

    if (headers.empty()) {
        error = "CSV header is empty.";
        return false;
    }

    const bool has_id =
        lowercase(trim(headers[0])) == "id";

    const std::size_t embedding_dimensions =
        headers.size() - (has_id ? 1 : 0);

    if (embedding_dimensions != target.get_dimension()) {
        error = "CSV dimensions do not match collection dimensions.";
        return false;
    }

    std::vector<PendingRecord> records;

    std::size_t line_number = 1;

    while (std::getline(file, line)) {
        ++line_number;

        if (trim(line).empty())
            continue;

        std::vector<std::string> fields;

        if (!parse_csv_line(line, fields)) {
            error = "Malformed CSV at line " +
                    std::to_string(line_number);
            return false;
        }

        if (fields.size() != headers.size()) {
            error = "Incorrect column count at line " +
                    std::to_string(line_number);
            return false;
        }

        PendingRecord record;
        record.has_id = has_id;

        std::size_t offset = 0;

        if (has_id) {
            if (!parse_id(fields[0], record.id)) {
                error = "Invalid ID at line " +
                        std::to_string(line_number);
                return false;
            }

            offset = 1;
        }

        record.embedding.reserve(embedding_dimensions);

        for (std::size_t i = offset; i < fields.size(); ++i) {
            float value;

            if (!parse_float(fields[i], value)) {
                error = "Invalid embedding value at line " +
                        std::to_string(line_number);
                return false;
            }

            record.embedding.push_back(value);
        }

        records.push_back(std::move(record));
    }

    if (file.bad()) {
        error = "Error occurred while reading CSV file.";
        return false;
    }

    if (records.empty()) {
        error = "CSV contains no embedding records.";
        return false;
    }

    return insert_records(records, target, error);
}


// ==================================================
// JSONL IMPORT
// ==================================================

bool import_jsonl(
    const std::string& filepath,
    collection& target,
    std::string& error
)
{
    std::ifstream file(filepath);

    if (!file.is_open()) {
        error = "Could not open JSONL file.";
        return false;
    }

    std::vector<PendingRecord> records;

    std::string line;
    std::size_t line_number = 0;

    while (std::getline(file, line)) {
        ++line_number;

        if (trim(line).empty())
            continue;

        try {
            const json object = json::parse(line);

            if (!object.is_object()) {
                error = "JSONL record must be an object at line " +
                        std::to_string(line_number);
                return false;
            }

            if (!object.contains("embedding") ||
                !object["embedding"].is_array()) {
                error = "Missing or invalid embedding at line " +
                        std::to_string(line_number);
                return false;
            }

            PendingRecord record;

            if (object.contains("id")) {
                if (!json_to_id(object["id"], record.id)) {
                    error = "Invalid ID at line " +
                            std::to_string(line_number);
                    return false;
                }

                record.has_id = true;
            }

            const auto& embedding = object["embedding"];

            if (embedding.size() != target.get_dimension()) {
                error = "Embedding dimension mismatch at line " +
                        std::to_string(line_number);
                return false;
            }

            record.embedding.reserve(embedding.size());

            for (const auto& item : embedding) {
                if (!item.is_number()) {
                    error = "Non-numeric embedding value at line " +
                            std::to_string(line_number);
                    return false;
                }

                const double number = item.get<double>();

                if (!std::isfinite(number) ||
                    number > std::numeric_limits<float>::max() ||
                    number < -std::numeric_limits<float>::max()) {
                    error = "Invalid float value at line " +
                            std::to_string(line_number);
                    return false;
                }

                record.embedding.push_back(
                    static_cast<float>(number)
                );
            }

            records.push_back(std::move(record));
        }
        catch (const json::exception&) {
            error = "Invalid JSON at line " +
                    std::to_string(line_number);
            return false;
        }
    }

    if (file.bad()) {
        error = "Error occurred while reading JSONL file.";
        return false;
    }

    if (records.empty()) {
        error = "JSONL file contains no records.";
        return false;
    }

    return insert_records(records, target, error);
}


// ==================================================
// NUMPY NPY IMPORT
// ==================================================

bool import_npy(
    const std::string& filepath,
    collection& target,
    std::string& error
)
{
    std::vector<unsigned char> bytes;

    if (!read_file_bytes(filepath, bytes, error))
        return false;

    // NPY magic: \x93NUMPY
    constexpr unsigned char magic[6] = {
        0x93, 'N', 'U', 'M', 'P', 'Y'
    };

    if (bytes.size() < 10 ||
        std::memcmp(bytes.data(), magic, 6) != 0) {
        error = "Invalid NumPy file magic.";
        return false;
    }

    const unsigned char major = bytes[6];
    const unsigned char minor = bytes[7];

    (void)minor;

    std::uint64_t header_length = 0;
    std::size_t header_offset = 0;

    if (major == 1) {
        if (bytes.size() < 10) {
            error = "Incomplete NumPy header.";
            return false;
        }

        header_length = read_u16_le(bytes.data() + 8);
        header_offset = 10;
    }
    else if (major == 2 || major == 3) {
        if (bytes.size() < 12) {
            error = "Incomplete NumPy header.";
            return false;
        }

        header_length = read_u32_le(bytes.data() + 8);
        header_offset = 12;
    }
    else {
        error = "Unsupported NumPy format version.";
        return false;
    }

    if (header_length == 0 ||
        header_length > bytes.size() - header_offset) {
        error = "Invalid NumPy header length.";
        return false;
    }

    const std::string header(
        reinterpret_cast<const char*>(
            bytes.data() + header_offset
        ),
        static_cast<std::size_t>(header_length)
    );

    std::string dtype;

    if (!extract_header_string(header, "descr", dtype)) {
        error = "Could not read NumPy datatype.";
        return false;
    }

    // Support float32 only.
    if (dtype != "<f4" &&
        dtype != "=f4" &&
        dtype != "|f4") {
        error = "Only little-endian float32 NumPy arrays are supported.";
        return false;
    }

    // Reject Fortran-order arrays.
    const auto fortran_position = header.find("fortran_order");

    if (fortran_position == std::string::npos) {
        error = "Invalid NumPy header.";
        return false;
    }

    const auto colon = header.find(':', fortran_position);

    if (colon == std::string::npos) {
        error = "Invalid NumPy header.";
        return false;
    }

    const std::string fortran_value =
        trim(header.substr(colon + 1, 5));

    if (fortran_value.rfind("True", 0) == 0) {
        error = "Fortran-order NumPy arrays are not supported.";
        return false;
    }

    std::uint64_t rows = 0;
    std::uint64_t dimensions = 0;

    if (!parse_npy_shape(header, rows, dimensions)) {
        error = "NumPy array must have a valid 2D shape.";
        return false;
    }

    if (dimensions != target.get_dimension()) {
        error = "NumPy dimensions do not match collection dimensions.";
        return false;
    }

    if (rows > std::numeric_limits<std::size_t>::max() /
               static_cast<std::size_t>(dimensions)) {
        error = "NumPy array size overflow.";
        return false;
    }

    const std::uint64_t value_count = rows * dimensions;

    if (value_count >
        (std::numeric_limits<std::uint64_t>::max() / 4)) {
        error = "NumPy payload size overflow.";
        return false;
    }

    const std::uint64_t payload_size = value_count * 4;

    const std::uint64_t data_offset =
        header_offset + header_length;

    if (payload_size != bytes.size() - data_offset) {
        error = "NumPy payload size does not match array shape.";
        return false;
    }

    std::vector<PendingRecord> records;
    records.reserve(static_cast<std::size_t>(rows));

    std::size_t offset = static_cast<std::size_t>(data_offset);

    for (std::uint64_t i = 0; i < rows; ++i) {
        PendingRecord record;
        record.has_id = false;

        record.embedding.reserve(
            static_cast<std::size_t>(dimensions)
        );

        for (std::uint64_t j = 0; j < dimensions; ++j) {
            const float value =
                decode_float32_le(bytes.data() + offset);

            offset += 4;

            if (!std::isfinite(value)) {
                error = "NumPy array contains invalid float values.";
                return false;
            }

            record.embedding.push_back(value);
        }

        records.push_back(std::move(record));
    }

    if (records.empty()) {
        error = "NumPy array contains no records.";
        return false;
    }

    return insert_records(records, target, error);
}


// ==================================================
// RAW F32 IMPORT
// ==================================================

bool import_f32(
    const std::string& filepath,
    collection& target,
    std::string& error
)
{
    std::vector<unsigned char> bytes;

    if (!read_file_bytes(filepath, bytes, error))
        return false;

    const std::size_t dimensions = target.get_dimension();

    if (dimensions == 0) {
        error = "Collection dimension cannot be zero.";
        return false;
    }

    if (dimensions >
        std::numeric_limits<std::size_t>::max() / 4) {
        error = "Collection dimension overflow.";
        return false;
    }

    const std::size_t bytes_per_record = dimensions * 4;

    if (bytes.empty() ||
        bytes.size() % bytes_per_record != 0) {
        error = "Raw F32 file size is not divisible by embedding size.";
        return false;
    }

    const std::size_t record_count =
        bytes.size() / bytes_per_record;

    std::vector<PendingRecord> records;
    records.reserve(record_count);

    std::size_t offset = 0;

    for (std::size_t i = 0; i < record_count; ++i) {
        PendingRecord record;
        record.has_id = false;

        record.embedding.reserve(dimensions);

        for (std::size_t j = 0; j < dimensions; ++j) {
            const float value =
                decode_float32_le(bytes.data() + offset);

            offset += 4;

            if (!std::isfinite(value)) {
                error = "Raw F32 file contains invalid float values.";
                return false;
            }

            record.embedding.push_back(value);
        }

        records.push_back(std::move(record));
    }

    return insert_records(records, target, error);
}

} // namespace vdb
