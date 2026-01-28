#pragma once
#include <array>
#include <cstdint>

namespace fem {

using index_t = std::int32_t;
using dof_t   = std::int32_t;
using real_t  = double;

using Vec2 = std::array<real_t, 2>;

} // namespace fem
