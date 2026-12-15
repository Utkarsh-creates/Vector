#pragma once

#include <cstdint>
#include <vector>

namespace vdb
{ // namespace used for distinction purposes
    struct VectorRecord
    {
        uint64_t id;               // unique id
        std::vector<float> values; // vector embeddings
    };

    struct SearchResult
    {
        std::uint64_t id;
        float distance;
    };

    struct compare
    {
        bool operator()(const SearchResult &a, const SearchResult &b) const
        {
            if (a.distance == b.distance)
            {
                return a.id < b.id;
            }
            return a.distance < b.distance;
        }

        enum class MetricType
        {
            EUCLIDEAN,
            SQUARED_EUCLIDEAN,
            COSINE_SIMILARITY,
            DOT_PRODUCT
        };
    };
}
