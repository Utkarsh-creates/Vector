#pragma once
#include <cstddef>
#include <vector>
#include <algorithm>
#include "vector_record.hpp"
#include "math/euclidean.hpp"
#include "math/cosine_similarity.hpp"
#include "math.hpp"
#include "search.hpp"
#include <queue>
#include <unordered_set>
namespace vdb
{
    class collection
    {
    private:
        std::size_t dimension; // size_t is an unsigned integer data type in C and C++ used to represent the size of objects in bytes and to index arrays
        std::vector<VectorRecord> data;
        std::uint64_t next_id = 1;

    public:
        explicit collection(std::size_t dimension);

        std::size_t get_dimension() const
        {
            return dimension;
        }

        // adds a value in the vector
        std::optional<std::uint64_t> add(const std::vector<float> &embedding)
        { // VectorRecord& passing object by reference
            if (embedding.size() == dimension)
            {
                VectorRecord record{next_id, embedding};
                data.push_back(record);
                return next_id++;
            }
            return std::nullopt;
        }
        bool add(const VectorRecord &record)
        { // VectorRecord& passing object by reference
            if (record.values.size() == dimension)
            {
                for (std::size_t i = 0; i < data.size(); i++)
                {
                    if (record.id == data[i].id)
                    {
                        return false;
                    }
                }
                data.push_back(record);
                return true;
            }
            return false;
        }

        // Overload for externally supplied ID
        bool add(const std::vector<float> &nums, std::uint64_t id)
        {
            if (nums.size() != dimension)
            {
                return false;
            }

            for (std::size_t i = 0; i < data.size(); i++)
            {
                if (data[i].id == id)
                {
                    return false;
                }
            }

            data.push_back(VectorRecord{id, nums});
            return true;
        }
        // returns the vector value of an id
        const VectorRecord *get(std::uint64_t id) const
        { // It means the function returns a pointer to a VectorRecord.
            for (std::size_t i = 0; i < data.size(); i++)
            {
                if (data[i].id == id)
                    return &data[i];
            }
            return nullptr;
        }
        // removes the vector from the data
        bool remove(std::uint64_t id)
        {
            for (std::size_t i = 0; i < data.size(); i++)
            {
                if (data[i].id == id)
                {
                    data.erase(data.begin() + i);
                    return true;
                }
            }
            return false;
        }

        // faster K-element search method
        std::vector<SearchResult> search(const std::vector<float> &nums, std::size_t k, MetricType metric) const
        {
            if (nums.size() != dimension || data.empty() || k == 0)
            {
                return {};
            }

            if (k > data.size())
            {
                k = data.size();
            }
            std::priority_queue<SearchResult, std::vector<SearchResult>, compare> vals(compare{metric});
            std::vector<SearchResult> answer(k);
            // Filling first K elements
            for (std::size_t i = 0; i < k; i++)
            {
                auto result = evaluate_metric(data[i].values, nums, metric);
                if (!result)
                {
                    return {};
                }
                vals.push({data[i].id, *result});
            }
            for (std::size_t j = k; j < data.size(); j++)
            {
                auto result = evaluate_metric(data[j].values, nums, metric);
                if (!result)
                {
                    return {};
                }
                SearchResult candidate{data[j].id, *result};
                if (is_better(candidate, vals.top(), metric))
                {
                    vals.pop();
                    vals.push(candidate);
                }
            }
            // extarcting the final result
            for (std::size_t n = k; n > 0; n--)
            {
                answer[n - 1] = vals.top();
                vals.pop();
            }
            return answer;
        }

        std::size_t size() const
        {
            return data.size();
        }
    };
}

// Top-K nearest neighbour search without priority heap

//         std::vector<SearchResult> search(const std::vector<float> &nums, std::size_t k) const
//         {
//             if (nums.size() != dimension || data.empty() || k == 0)
//                 return {};

//             if (k > data.size())
//                 k = data.size();

//             std::vector<SearchResult> answer(k);

//             // Initialise the first K candidates
//             for (std::size_t i = 0; i < k; i++)
//             {
//                 std::optional<float> result =
//                     euclidean(data[i].values, nums);

//                 if (!result)
//                     return {};

//                 answer[i].id = data[i].id;
//                 answer[i].distance = *result;
//             }

//             // Process the remaining records
//             for (std::size_t m = k; m < data.size(); m++)
//             {
//                 std::optional<float> result =
//                     euclidean(data[m].values, nums);

//                 if (!result)
//                     return {};

//                 float current_distance = *result;

//                 // Find the worst candidate currently in answer
//                 float max_distance = answer[0].distance;
//                 std::size_t max_index = 0;

//                 for (std::size_t j = 1; j < k; j++)
//                 {
//                     if (answer[j].distance > max_distance ||
//                         (answer[j].distance == max_distance &&
//                          answer[j].id > answer[max_index].id))
//                     {
//                         max_distance = answer[j].distance;
//                         max_index = j;
//                     }
//                 }

//                 // Replace the worst candidate if the new one is better
//                 if (current_distance < max_distance ||
//                     (current_distance == max_distance &&
//                      data[m].id < answer[max_index].id))
//                 {
//                     answer[max_index].id = data[m].id;
//                     answer[max_index].distance = current_distance;
//                 }
//             }

//             // Sort by distance, then by ID
//             std::sort(answer.begin(), answer.end(),
//                       [](const SearchResult &a, const SearchResult &b)
//                       {
//                           if (a.distance == b.distance)
//                               return a.id < b.id;

//                           return a.distance < b.distance;
//                       });

//             return answer;
//         }

// searches the nearest vector based on the input
// std::optional<SearchResult> search(const std::vector<float> &vec) const
// {
//     if (data.empty())
//     {
//         return std::nullopt;
//     }
//     else if (vec.size() == dimension)
//     {
//         SearchResult sl;
//         float close = 0;
//         std::uint64_t info_id = data[0].id;
//         close = *euclidean(data[0].values, vec);
//         for (std::size_t i = 1; i < data.size(); i++)
//         {
//             float min;
//             std::optional<float> result = euclidean(data[i].values, vec);

//             min = *result;
//             if (min < close)
//             {
//                 close = min;
//                 info_id = data[i].id;
//             }
//         }
//         sl.id = info_id;
//         sl.distance = close;
//         return sl;
//     }
//     return std::nullopt;
// }