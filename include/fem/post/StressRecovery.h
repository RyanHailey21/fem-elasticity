#ifndef FEM_POST_STRESSRECOVERY_H
#define FEM_POST_STRESSRECOVERY_H

#include <fem/common/Types.h>
#include <fem/mesh/Mesh.h>

namespace fem {
namespace post {

class StressRecovery {
public:
    static VectorX computeNodalStresses(const mesh::Mesh& mesh, const VectorX& displacement);
};

} // namespace post
} // namespace fem

#endif // FEM_POST_STRESSRECOVERY_H
