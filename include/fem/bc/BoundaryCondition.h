#ifndef FEM_BC_BOUNDARYCONDITION_H
#define FEM_BC_BOUNDARYCONDITION_H

#include <fem/common/Types.h>

namespace fem {
namespace bc {

enum class BCType {
    Dirichlet,
    Neumann
};

struct BoundaryCondition {
    int nodeId;
    int dof; // 0 for x, 1 for y, 2 for z
    Scalar value;
    BCType type;
};

} // namespace bc
} // namespace fem

#endif // FEM_BC_BOUNDARYCONDITION_H
