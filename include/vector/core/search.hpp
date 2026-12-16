#pragma once
namespace vdb
{
    struct compare
    {
        MetricType metric;
        bool operator()(const SearchResult &a, const SearchResult &b) const
        {
            return is_better(a, b, metric);
        }
    };
}