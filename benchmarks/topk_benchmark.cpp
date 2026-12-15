/*
The following benchmark is AI generated, this is the only part of the project where AI is used for accurate benchmarking
*/



#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

#include "vector/core/vector_record.hpp"
#include "vector/core/collection.hpp"

using Clock = std::chrono::steady_clock;

bool same_results(
    const std::vector<vdb::SearchResult>& a,
    const std::vector<vdb::SearchResult>& b)
{
    if (a.size() != b.size())
        return false;

    for (std::size_t i = 0; i < a.size(); i++)
    {
        if (a[i].id != b[i].id ||
            std::abs(a[i].distance - b[i].distance) > 1e-5f)
            return false;
    }

    return true;
}

template <typename SearchFunction>
double benchmark(
    SearchFunction search_function,
    const std::vector<float>& query,
    std::size_t iterations)
{
    // Warm-up
    for (int i = 0; i < 10; i++)
        search_function(query);

    auto start = Clock::now();

    for (std::size_t i = 0; i < iterations; i++)
        search_function(query);

    auto end = Clock::now();

    return std::chrono::duration<double, std::micro>(
        end - start
    ).count() / iterations;
}

int main()
{
    constexpr std::size_t N = 10000;
    constexpr std::size_t DIM = 128;
    constexpr std::size_t ITERATIONS = 100;

    std::cout << "Generating dataset...\n";

    vdb::collection database(DIM);

    std::mt19937 generator(42);
    std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);

    for (std::size_t i = 0; i < N; i++)
    {
        vdb::VectorRecord record;
        record.id = i + 1;
        record.values.reserve(DIM);

        for (std::size_t j = 0; j < DIM; j++)
            record.values.push_back(distribution(generator));

        database.add(record);
    }

    std::vector<float> query(DIM);

    for (auto& value : query)
        value = distribution(generator);

    std::cout << "Dataset ready: "
              << N << " vectors, "
              << DIM << " dimensions\n";

    std::cout << "\n========== TOP-K BENCHMARK ==========\n";

    std::cout << std::fixed << std::setprecision(3);

    for (std::size_t k : {10, 50, 100})
    {
        std::cout << "\nK = " << k << "\n";

        auto normal = database.search(query, k);
        auto fast = database.fastsearch(query, k);

        if (!same_results(normal, fast))
        {
            std::cout << "CORRECTNESS CHECK FAILED!\n";
            return 1;
        }

        double normal_time = benchmark(
            [&](const auto& q) {
                return database.search(q, k);
            },
            query,
            ITERATIONS
        );

        double fast_time = benchmark(
            [&](const auto& q) {
                return database.fastsearch(q, k);
            },
            query,
            ITERATIONS
        );

        std::cout << "Bounded Vector: "
                  << normal_time << " us/query\n";

        std::cout << "Priority Queue: "
                  << fast_time << " us/query\n";

        std::cout << "Speedup: "
                  << normal_time / fast_time
                  << "x\n";
    }

    std::cout << "\n========== BENCHMARK COMPLETE ==========\n";

    return 0;
}
