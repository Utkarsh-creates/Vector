
#pragma once

#include <string>

#include "vector/core/collection.hpp"

namespace vdb {

    bool import_vec(
        const std::string& filepath,
        collection& target,
        std::string& error
    );

}
