#pragma once

#include <cstdint>
#include <vector>

namespace vdb
{ // namespace used for distinction purposes
    struct VectorRecord
    {
        std::uint64_t id;               // unique id
        std::vector<float> values; // vector embeddings
    };

    struct SearchResult
    {
        std::uint64_t id;
        float distance;
    };

    enum class MetricType
        {
            EUCLIDEAN,
            SQUARED_EUCLIDEAN,
            COSINE_SIMILARITY,
            DOT_PRODUCT
        };
}
