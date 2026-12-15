
#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

#include "vector/core/vector_record.hpp"
#include "vector/core/collection.hpp"

int main()
{
    vdb::VectorRecord vols1{101, {5, 2, 4, 6, 7}};
    vdb::VectorRecord vols2{102, {3, 8, 1, 5, 9}};
    vdb::VectorRecord vols3{103, {6, 4, 7, 2, 8}};
    vdb::VectorRecord vols4{104, {1, 5, 9, 3, 6}};
    vdb::VectorRecord vols5{105, {7, 2, 5, 8, 4}};
    vdb::VectorRecord vols6{205, {2, 5, 8, 4}};

    std::vector<vdb::VectorRecord> set = {
        vols1, vols2, vols3, vols4, vols5, vols6
    };

    vdb::collection test(5);

    // Testing add
    for (const auto& record : set)
    {
        if (test.add(record))
            std::cout << "Added Value " << record.id << "\n";
        else
            std::cout << "Could not add Value " << record.id << "\n";
    }

    // Testing duplicate insertion
    if (!test.add(set[1]))
        std::cout << "Duplicate record rejected\n";

    // Testing single nearest neighbour
    std::vector<float> test_vector(5, 1);

    std::optional<vdb::SearchResult> search =
        test.search(test_vector);

    if (search)
    {
        std::cout << "\nSingle nearest neighbour:\n";
        std::cout << "ID: " << search->id << "\n";
        std::cout << "Distance: " << search->distance << "\n";

        // Testing get
        const vdb::VectorRecord* result = test.get(search->id);

        if (result != nullptr)
        {
            std::cout << "Retrieved ID: " << result->id << "\n";
        }

        // Testing remove
        if (test.remove(search->id))
            std::cout << "Removed nearest vector\n";
    }
    else
    {
        std::cout << "Single search returned no results\n";
    }

    // Testing Top-K nearest neighbour search
    std::vector<float> query(5, 1);
    std::size_t k = 3;

    std::vector<vdb::SearchResult> top_k =
        test.search(query, k);

    std::cout << "\nTop-" << k << " nearest neighbours:\n";

    if (!top_k.empty())
    {
        for (std::size_t i = 0; i < top_k.size(); i++)
        {
            std::cout
                << "Rank: " << i + 1
                << " | ID: " << top_k[i].id
                << " | Distance: " << top_k[i].distance
                << "\n";
        }
    }
    else
    {
        std::cout << "No results returned\n";
    }

    // Testing removal of remaining records
    std::cout << "\nRemoving remaining records:\n";

    for (const auto& record : set)
    {
        if (test.remove(record.id))
            std::cout << "Removed ID " << record.id << "\n";
    }

    // Testing search on an empty collection
    std::vector<vdb::SearchResult> empty_search =
        test.search(query, 3);

    if (empty_search.empty())
        std::cout << "\nEmpty collection test passed\n";

    return 0;
}