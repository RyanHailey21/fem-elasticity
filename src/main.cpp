#include <algorithm>
#include <iostream>
#include <limits>

#include "fem/elements/Tri3.h"
#include "fem/mesh/GmshReader.h"
#include "fem/mesh/Mesh.h"

int main() {
  fem::Mesh mesh;
  fem::GmshReader::read("examples/patch_test/patch.msh", mesh);

  std::cout << "Loaded mesh:\n";
  std::cout << "  nodes:  " << mesh.num_nodes() << "\n";
  std::cout << "  tris:   " << mesh.num_elements() << "\n";
  std::cout << "  edges:  " << mesh.boundary_edges.size() << "\n";
  std::cout << "  dofs:   " << mesh.num_dofs() << "\n";

  double amin = std::numeric_limits<double>::infinity();
  double amax = 0.0;

  for (const auto& e : mesh.elements) {
    const double a = fem::Tri3::area(mesh, e);
    amin = std::min(amin, a);
    amax = std::max(amax, a);
  }

  std::cout << "  tri area min/max: " << amin << " / " << amax << "\n";
  return 0;
}
