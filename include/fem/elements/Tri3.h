#pragma once

#include <array>
#include "fem/common/Types.h"

namespace fem {

class Mesh;
struct Element;

// 3-node linear triangle (Tri3) for 2D problems.
class Tri3 {
public:
  // Signed area (positive if nodes are CCW)
  static real_t signed_area(const Mesh& mesh, const Element& e);

  // Absolute area
  static real_t area(const Mesh& mesh, const Element& e);

  // Gradients of shape functions in physical coordinates:
  // dNdx[i] = ∂Ni/∂x, dNdy[i] = ∂Ni/∂y, for i=0..2
  // Constant over a linear triangle.
  static void shape_gradients(const Mesh& mesh,
                              const Element& e,
                              std::array<real_t, 3>& dNdx,
                              std::array<real_t, 3>& dNdy);
};

} // namespace fem
