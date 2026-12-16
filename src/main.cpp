
#include <iostream>
#include <vector>
#include <cassert>
#include <cmath>

#include "vector/core/collection.hpp"

int main()
{
    vdb::collection db(3);

    db.add({101, {1.0f, 0.0f, 0.0f}});
    db.add({102, {0.0f, 1.0f, 0.0f}});
    db.add({103, {2.0f, 0.0f, 0.0f}});
    db.add({104, {-1.0f, 0.0f, 0.0f}});
    db.add({105, {1.0f, 1.0f, 0.0f}});

    std::vector<float> query = {1.0f, 0.0f, 0.0f};

    int passed = 0;
    int failed = 0;

    auto check = [&](const std::string& name, bool condition)
    {
        if (condition)
        {
            std::cout << "[PASS] " << name << '\n';
            passed++;
        }
        else
        {
            std::cout << "[FAIL] " << name << '\n';
            failed++;
        }
    };

    // 1. All four metrics return the expected ranking
    {
        auto euclidean = db.search(query, 5, vdb::MetricType::EUCLIDEAN);
        auto squared = db.search(query, 5, vdb::MetricType::SQUARED_EUCLIDEAN);
        auto cosine = db.search(query, 5, vdb::MetricType::COSINE_SIMILARITY);
        auto dot = db.search(query, 5, vdb::MetricType::DOT_PRODUCT);

        check("Euclidean ordering",
            euclidean.size() == 5 &&
            euclidean[0].id == 101 &&
            euclidean[1].id == 103 &&
            euclidean[2].id == 105 &&
            euclidean[3].id == 102 &&
            euclidean[4].id == 104);

        check("Squared Euclidean ordering",
            squared.size() == 5 &&
            squared[0].id == 101 &&
            squared[1].id == 103 &&
            squared[2].id == 105 &&
            squared[3].id == 102 &&
            squared[4].id == 104);

        check("Cosine similarity ordering",
            cosine.size() == 5 &&
            cosine[0].id == 101 &&
            cosine[1].id == 103 &&
            cosine[2].id == 105 &&
            cosine[3].id == 102 &&
            cosine[4].id == 104);

        check("Dot product ordering",
            dot.size() == 5 &&
            dot[0].id == 103 &&
            dot[1].id == 101 &&
            dot[2].id == 105 &&
            dot[3].id == 102 &&
            dot[4].id == 104);
    }

    // 2. K = 1
    {
        auto result = db.search(query, 1, vdb::MetricType::EUCLIDEAN);

        check("K = 1 returns one best result",
            result.size() == 1 && result[0].id == 101);
    }

    // 3. K greater than collection size
    {
        auto result = db.search(query, 10, vdb::MetricType::EUCLIDEAN);

        check("K > N returns all records",
            result.size() == 5);
    }

    // 4. K = 0
    {
        auto result = db.search(query, 0, vdb::MetricType::EUCLIDEAN);

        check("K = 0 returns empty result",
            result.empty());
    }

    // 5. Invalid query dimensions
    {
        std::vector<float> invalid_query = {1.0f, 2.0f};

        auto result = db.search(
            invalid_query, 3, vdb::MetricType::EUCLIDEAN);

        check("Invalid dimensions return empty result",
            result.empty());
    }

    // 6. Empty collection
    {
        vdb::collection empty_db(3);

        auto result = empty_db.search(
            query, 3, vdb::MetricType::EUCLIDEAN);

        check("Empty collection returns empty result",
            result.empty());
    }

    // 7. Zero-vector query with cosine similarity
    {
        std::vector<float> zero_query = {0.0f, 0.0f, 0.0f};

        auto result = db.search(
            zero_query, 3, vdb::MetricType::COSINE_SIMILARITY);

        check("Zero query with cosine returns empty result",
            result.empty());
    }

    // 8. Equal-score tie-breaking
    {
        vdb::collection tie_db(2);

        tie_db.add({300, {1.0f, 0.0f}});
        tie_db.add({100, {1.0f, 0.0f}});
        tie_db.add({200, {1.0f, 0.0f}});

        std::vector<float> tie_query = {0.0f, 0.0f};

        auto result = tie_db.search(
            tie_query, 3, vdb::MetricType::EUCLIDEAN);

        check("Equal scores sorted by smaller ID",
            result.size() == 3 &&
            result[0].id == 100 &&
            result[1].id == 200 &&
            result[2].id == 300);
    }

    std::cout << "\n============================\n";
    std::cout << "M6 TEST SUMMARY\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "============================\n";

    return failed == 0 ? 0 : 1;
}
