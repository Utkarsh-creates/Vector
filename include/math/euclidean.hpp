#pragma once
#include <vector>
#include <optional>
#include <cmath>
#include <cstddef>

namespace vdb
{
    inline std::optional<float> euclidean(const std::vector<float> &nums1, const std::vector<float> &nums2)
    {
        if (nums1.size() == nums2.size())
        {
            float sum = 0;
            for (std::size_t i = 0; i < nums1.size(); i++)
            {
                float diff = nums1[i] - nums2[i];
                sum += diff * diff;
            }
            return std::sqrt(sum);
        }
        return std::nullopt;
    }

    inline std::optional<float> squared_euclidean(const std::vector<float> &nums1, const std::vector<float> &nums2)
    {
        if (nums1.size() == nums2.size())
        {
            float sum = 0;
            for (std::size_t i = 0; i < nums1.size(); i++)
            {
                float diff = nums1[i] - nums2[i];
                sum += diff * diff;
            }
            return (sum);
        }
        return std::nullopt;
    }
}