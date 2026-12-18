
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <unordered_map>

#include <nlohmann/json.hpp>

#include "vector/core/collection.hpp"
#include "vector/core/vec_io.hpp"

using json = nlohmann::json;

struct Passage {
    std::string section;
    std::string text;
};

int main() {

    // ------------------------------------------
    // 1. Create collection and import embeddings
    // ------------------------------------------

    vdb::collection db(384);

    std::string error;

    const std::string vec_path =
        "D:/csprojects/Vector/preprocessing/output/frankenstein.vec";

    if (!vdb::import_vec(vec_path, db, error)) {
        std::cerr << "Import failed: " << error << '\n';
        return 1;
    }

    std::cout << "Import successful!\n";
    std::cout << "Imported records: " << db.size() << '\n';
    std::cout << "Collection dimensions: "
              << db.get_dimension() << "\n\n";


    // ------------------------------------------
    // 2. Load metadata from JSONL
    // ------------------------------------------

    const std::string metadata_path =
        "D:/csprojects/Vector/preprocessing/output/metadata.jsonl";

    std::ifstream metadata_file(metadata_path);

    if (!metadata_file.is_open()) {
        std::cerr << "Could not open metadata file.\n";
        return 1;
    }

    // VECTOR ID -> Original passage
    std::unordered_map<std::uint64_t, Passage> passages;

    std::string line;
    std::size_t line_number = 0;

    try {

        while (std::getline(metadata_file, line)) {

            if (line.empty()) {
                continue;
            }

            json record = json::parse(line);

            std::uint64_t chunk_id =
                record.at("chunk_id").get<std::uint64_t>();

            std::string section =
                record.at("section").get<std::string>();

            std::string text =
                record.at("text").get<std::string>();

            // Chunk IDs start at 0.
            // VECTOR IDs start at 1.
            std::uint64_t vector_id = chunk_id + 1;

            passages.emplace(
                vector_id,
                Passage{section, text}
            );

            ++line_number;
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Metadata parsing failed: "
                  << e.what() << '\n';
        return 1;
    }

    metadata_file.close();

    std::cout << "Metadata records loaded: "
              << passages.size() << "\n\n";


    // ------------------------------------------
    // 3. Load query embedding
    // ------------------------------------------

    const std::string query_path =
        "D:/csprojects/Vector/preprocessing/output/query.bin";

    std::ifstream query_file(query_path, std::ios::binary);

    if (!query_file.is_open()) {
        std::cerr << "Could not open query embedding.\n";
        return 1;
    }

    const std::size_t dimensions = db.get_dimension();

    std::vector<float> query(dimensions);

    query_file.read(
        reinterpret_cast<char*>(query.data()),
        static_cast<std::streamsize>(
            dimensions * sizeof(float)
        )
    );

    if (!query_file ||
        query_file.peek() != std::ifstream::traits_type::eof()) {

        std::cerr << "Invalid query embedding file.\n";
        return 1;
    }

    query_file.close();

    std::cout << "Query embedding loaded: "
              << query.size() << " dimensions\n";


    // ------------------------------------------
    // 4. Perform Top-K search
    // ------------------------------------------

    const std::size_t k = 5;

    auto results = db.search(
        query,
        k,
        vdb::MetricType::COSINE_SIMILARITY
    );


    // ------------------------------------------
    // 5. Display results with original text
    // ------------------------------------------

    std::cout << "\n========== VECTOR SEARCH ==========\n";

    if (results.empty()) {
        std::cout << "No results found.\n";
        return 0;
    }

    for (const auto& result : results) {

        std::cout << "\n----------------------------------\n";

        std::cout << "VECTOR ID: " << result.id << '\n';
        std::cout << "Similarity: " << result.distance << '\n';

        auto it = passages.find(result.id);

        if (it == passages.end()) {
            std::cout << "Original passage not found.\n";
            continue;
        }

        std::cout << "Section: " << it->second.section << '\n';

        std::cout << "\nPassage:\n";
        std::cout << it->second.text << '\n';
    }

    std::cout << "\n===================================\n";

    return 0;
}
