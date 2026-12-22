
#pragma once

#include <string>

#include "vector/core/collection.hpp"

namespace vdb {

    // CSV: header row, optional first column named "id".
    bool import_csv(
        const std::string& filepath,
        collection& target,
        std::string& error
    );

    // JSONL: one object per line, with an "embedding" array
    // and an optional "id" field.
    bool import_jsonl(
        const std::string& filepath,
        collection& target,
        std::string& error
    );

    // NumPy: 2D float32 array with shape (N, D).
    // IDs are automatically generated.
    bool import_npy(
        const std::string& filepath,
        collection& target,
        std::string& error
    );

    // Raw binary: contiguous little-endian float32 values.
    // Dimension is obtained from the target collection.
    // IDs are automatically generated.
    bool import_f32(
        const std::string& filepath,
        collection& target,
        std::string& error
    );

}
