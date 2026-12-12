#pragma once
#include <cstddef>
#include <vector>
#include "vector_record.hpp"
#include "math/euclidean.hpp"
#include "math/cosine_similarity.hpp"
namespace vdb
{
    class collection
    {
    private:
        std::size_t dimension; // size_t is an unsigned integer data type in C and C++ used to represent the size of objects in bytes and to index arrays
        std::vector<VectorRecord> data;

    public:
        explicit collection(std::size_t dimension);

        // adds a value in the vector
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

        // searches the nearest vector based on the input
        std::optional<SearchResult> search(const std::vector<float> &vec) const
        {
            if (data.empty())
            {
                return std::nullopt;
            }
            else if (vec.size() == dimension)
            {
                SearchResult sl;
                float close = 0;
                std::uint64_t info_id = data[0].id;
                close = *euclidean(data[0].values, vec);
                for (std::size_t i = 1; i < data.size(); i++)
                {
                    float min;
                    std::optional<float> result = euclidean(data[i].values, vec);

                    min = *result;
                    if (min < close)
                    {
                        close = min;
                        info_id = data[i].id;
                    }
                }
                sl.id = info_id;
                sl.distance = close;
                return sl;
            }
            return std::nullopt;
        }
    };
}