
#include <windows.h>
#include <shellapi.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

#include "vector/core/collection.hpp"
#include "vector/core/vec_io.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;


// --------------------------------------------------
// Configuration
// --------------------------------------------------

constexpr std::size_t VECTOR_DIMENSIONS = 512;
constexpr std::size_t TOP_K = 3;

const fs::path OUTPUT_DIR = "preprocessing/output";

const fs::path VECTOR_FILE =
    OUTPUT_DIR / "flickr8k.vec";

const fs::path QUERY_FILE =
    OUTPUT_DIR / "query.bin";

const fs::path METADATA_FILE =
    OUTPUT_DIR / "metadata.jsonl";


// --------------------------------------------------
// Load query embedding
// --------------------------------------------------

bool load_query(
    const fs::path& filepath,
    std::vector<float>& query
) {

    std::ifstream file(filepath, std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Could not open query.bin\n";
        return false;
    }

    file.seekg(0, std::ios::end);

    const auto file_size = file.tellg();

    if (file_size != static_cast<std::streamoff>(
        VECTOR_DIMENSIONS * sizeof(float)
    )) {
        std::cerr << "Invalid query embedding size.\n";
        return false;
    }

    file.seekg(0, std::ios::beg);

    query.resize(VECTOR_DIMENSIONS);

    if (!file.read(
        reinterpret_cast<char*>(query.data()),
        static_cast<std::streamsize>(
            VECTOR_DIMENSIONS * sizeof(float)
        )
    )) {
        std::cerr << "Failed to read query embedding.\n";
        return false;
    }

    return true;
}


// --------------------------------------------------
// Load metadata
// --------------------------------------------------

bool load_metadata(
    const fs::path& filepath,
    std::unordered_map<std::uint64_t, std::string>& metadata
) {

    std::ifstream file(filepath);

    if (!file.is_open()) {
        std::cerr << "Could not open metadata.jsonl\n";
        return false;
    }

    std::string line;

    while (std::getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        try {

            json record = json::parse(line);

            const auto id =
                record.at("vector_id").get<std::uint64_t>();

            const auto image =
                record.at("image_file").get<std::string>();

            metadata[id] = image;

        }
        catch (const std::exception& e) {

            std::cerr << "Invalid metadata record: "
                      << e.what() << '\n';

            return false;
        }
    }

    return true;
}


// --------------------------------------------------
// Open image in Windows default viewer
// --------------------------------------------------

bool open_image(const fs::path& filepath) {

    const std::wstring absolute_path =
        fs::absolute(filepath).wstring();

    HINSTANCE result = ShellExecuteW(
        nullptr,
        L"open",
        absolute_path.c_str(),
        nullptr,
        nullptr,
        SW_SHOWNORMAL
    );

    return reinterpret_cast<std::intptr_t>(result) > 32;
}


// --------------------------------------------------
// Main
// --------------------------------------------------

int main() {

    std::cout << "====================================\n";
    std::cout << "       VECTOR IMAGE SEARCH\n";
    std::cout << "====================================\n\n";


    // ----------------------------------------------
    // Load image collection
    // ----------------------------------------------

    std::cout << "Loading image vectors...\n";

    vdb::collection database(VECTOR_DIMENSIONS);

    std::string error;

    if (!vdb::import_vec(
        VECTOR_FILE.string(),
        database,
        error
    )) {

        std::cerr << "Import failed: " << error << '\n';
        return 1;
    }

    std::cout << "Loaded " << database.size()
              << " image vectors.\n";


    // ----------------------------------------------
    // Load metadata
    // ----------------------------------------------

    std::unordered_map<std::uint64_t, std::string> metadata;

    if (!load_metadata(METADATA_FILE, metadata)) {
        return 1;
    }

    std::cout << "Loaded " << metadata.size()
              << " metadata records.\n";


    // ----------------------------------------------
    // Load query embedding
    // ----------------------------------------------

    std::vector<float> query;

    if (!load_query(QUERY_FILE, query)) {
        return 1;
    }

    std::cout << "Loaded query embedding.\n";


    // ----------------------------------------------
    // Search
    // ----------------------------------------------

    std::cout << "\nSearching for the closest images...\n\n";

    const auto results = database.search(
        query,
        TOP_K,
        vdb::MetricType::COSINE_SIMILARITY
    );


    // ----------------------------------------------
    // Display and open results
    // ----------------------------------------------

    if (results.empty()) {
        std::cout << "No matching images found.\n";
        return 0;
    }

    std::cout << "TOP " << results.size()
              << " MATCHING IMAGES\n\n";

    for (std::size_t i = 0; i < results.size(); ++i) {

        const auto& result = results[i];

        auto it = metadata.find(result.id);

        if (it == metadata.end()) {

            std::cout << i + 1
                      << ". Missing metadata for ID "
                      << result.id << '\n';

            continue;
        }

        const fs::path image_path =
            OUTPUT_DIR / fs::path(it->second);

        std::cout << i + 1 << ". Image ID: "
                  << result.id << '\n';

        std::cout << "   Similarity: "
                  << result.distance << '\n';

        std::cout << "   Image: "
                  << image_path.string() << '\n';

        if (!fs::exists(image_path)) {

            std::cout << "   Image file not found.\n\n";
            continue;
        }

        if (open_image(image_path)) {
            std::cout << "   Opened successfully.\n\n";
        }
        else {
            std::cout << "   Could not open image.\n\n";
        }
    }

    std::cout << "Search completed.\n";

    return 0;
}
