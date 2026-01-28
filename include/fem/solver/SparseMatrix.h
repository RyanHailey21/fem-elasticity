#ifndef FEM_SOLVER_SPARSEMATRIX_H
#define FEM_SOLVER_SPARSEMATRIX_H

#include <fem/common/Types.h>
#include <Eigen/Sparse>

namespace fem {
namespace solver {

using SparseMatrix = Eigen::SparseMatrix<Scalar>;

} // namespace solver
} // namespace fem

#endif // FEM_SOLVER_SPARSEMATRIX_H
