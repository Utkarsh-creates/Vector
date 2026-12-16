#pragma once
#include "vector_record.hpp"
#include "math/euclidean.hpp"
#include "math/dotproduct.hpp"
#include "math/cosine_similarity.hpp"
#include <optional>
namespace vdb
{
    inline std::optional<float> evaluate_metric(const std::vector<float> &a, const std::vector<float> &b, MetricType metric)
    {
        switch (metric)
        {
        case MetricType::EUCLIDEAN:
            return euclidean(a, b);

        case MetricType::SQUARED_EUCLIDEAN:
            return squared_euclidean(a, b);

        case MetricType::COSINE_SIMILARITY:
            return cossim(a, b);

        case MetricType::DOT_PRODUCT:
            return dot(a, b);

        default:
            return std::nullopt;
        }
    }

    inline bool is_better(const SearchResult &a, const SearchResult &b, MetricType metric)
    {
        switch (metric)
        {
        case MetricType::EUCLIDEAN:
        case MetricType::SQUARED_EUCLIDEAN:
            if (a.distance == b.distance)
                return a.id < b.id;
            return a.distance < b.distance;

        case MetricType::COSINE_SIMILARITY:
        case MetricType::DOT_PRODUCT:
            if (a.distance == b.distance)
                return a.id < b.id;
            return a.distance > b.distance;

        default:
            return false;
        }
    }
}