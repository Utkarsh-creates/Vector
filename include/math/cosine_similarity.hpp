#pragma once
#include "dotproduct.hpp"
#include <cmath>
namespace vdb
{
    inline std::optional<float> cossim(const std::vector<float> &vec1, const std::vector<float> &vec2)
    {
        std::optional<float> value = dot(vec1, vec2);
        if (value != std::nullopt)
        {
            float magni1 = 0;
            float magni2 = 0;
            float sums = 0;
            for (std::size_t i = 0; i < vec1.size(); i++)
            {
                sums += vec1[i] * vec1[i];
            }
            magni1 = std::sqrt(sums);
            sums = 0;
            for (std::size_t i = 0; i < vec2.size(); i++)
            {
                sums += vec2[i] * vec2[i];
            }
            magni2 = std::sqrt(sums);

            if (magni1 != 0 && magni2 != 0)
            {
                float deno = (magni1 * magni2);
                return value.value() / deno;
            }
            else
            {
                return std::nullopt;
            }
        }
        return std::nullopt;
    }
}