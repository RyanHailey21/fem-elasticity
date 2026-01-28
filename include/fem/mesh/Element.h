#pragma once
#include <array>
#include "fem/common/Types.h"

namespace fem {

    struct Element{
        std::array<index_t, 3> conn{};
        index_t physical_tag = 0;
    };
}