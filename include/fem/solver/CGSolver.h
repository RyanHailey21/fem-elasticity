#ifndef FEM_SOLVER_CGSOLVER_H
#define FEM_SOLVER_CGSOLVER_H

#include <fem/common/Types.h>
#include <fem/solver/SparseMatrix.h>

namespace fem {
namespace solver {

class CGSolver {
public:
    static VectorX solve(const SparseMatrix& A, const VectorX& b);
};

} // namespace solver
} // namespace fem

#endif // FEM_SOLVER_CGSOLVER_H
