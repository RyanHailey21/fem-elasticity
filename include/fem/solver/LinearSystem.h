#ifndef FEM_SOLVER_LINEARSYSTEM_H
#define FEM_SOLVER_LINEARSYSTEM_H

#include <fem/solver/SparseMatrix.h>
#include <fem/common/Types.h>

namespace fem {
namespace solver {

class LinearSystem {
public:
    SparseMatrix K;
    VectorX f;
    VectorX u;

    void initialize(int size);
    void applyBCs();
};

} // namespace solver
} // namespace fem

#endif // FEM_SOLVER_LINEARSYSTEM_H
