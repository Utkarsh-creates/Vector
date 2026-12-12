#pragma once
#include <cstddef>
#include <vector>
#include <optional>

namespace vdb
{
    inline std::optional<float> dot(const std::vector<float> &nums1, const std::vector<float> &nums2)
    {
        float sum = 0.0;
        if (nums1.size() != nums2.size())
        {
            return std::nullopt;
        }
        else
        {
            for (std::size_t i = 0; i < nums1.size(); i++)
            {
                sum += nums1[i] * nums2[i];
            }
            return sum;
        }
    }

}
