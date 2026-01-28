#include "fem/elements/Tri3.h"

#include <cmath>
#include "fem/mesh/Element.h"
#include "fem/mesh/Mesh.h"
#include "fem/common/Utilities.h"

namespace fem {

real_t Tri3::signed_area(const Mesh& mesh, const Element& e) {
  const auto& a = mesh.nodes[e.conn[0]].x;
  const auto& b = mesh.nodes[e.conn[1]].x;
  const auto& c = mesh.nodes[e.conn[2]].x;

  const real_t x1 = a[0], y1 = a[1];
  const real_t x2 = b[0], y2 = b[1];
  const real_t x3 = c[0], y3 = c[1];

  // 2A = det([x2-x1, x3-x1; y2-y1, y3-y1])
  const real_t twiceA = (x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1);
  return static_cast<real_t>(0.5) * twiceA;
}

real_t Tri3::area(const Mesh& mesh, const Element& e) {
  return std::abs(signed_area(mesh, e));
}

void Tri3::shape_gradients(const Mesh& mesh,
                           const Element& e,
                           std::array<real_t, 3>& dNdx,
                           std::array<real_t, 3>& dNdy) {
  const auto& a = mesh.nodes[e.conn[0]].x;
  const auto& b = mesh.nodes[e.conn[1]].x;
  const auto& c = mesh.nodes[e.conn[2]].x;

  const real_t x1 = a[0], y1 = a[1];
  const real_t x2 = b[0], y2 = b[1];
  const real_t x3 = c[0], y3 = c[1];

  const real_t twiceA = (x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1);
  utils::ensure(std::abs(twiceA) > 1e-20, "Degenerate triangle: area ~ 0.");

  // For linear triangle:
  // N1 = (a1 + b1 x + c1 y) / (2A), etc.
  // Gradients are constant:
  // ∂N1/∂x = (y2 - y3) / (2A), ∂N1/∂y = (x3 - x2) / (2A)
  // ∂N2/∂x = (y3 - y1) / (2A), ∂N2/∂y = (x1 - x3) / (2A)
  // ∂N3/∂x = (y1 - y2) / (2A), ∂N3/∂y = (x2 - x1) / (2A)

  dNdx[0] = (y2 - y3) / twiceA;
  dNdy[0] = (x3 - x2) / twiceA;

  dNdx[1] = (y3 - y1) / twiceA;
  dNdy[1] = (x1 - x3) / twiceA;

  dNdx[2] = (y1 - y2) / twiceA;
  dNdy[2] = (x2 - x1) / twiceA;
}

} // namespace fem
