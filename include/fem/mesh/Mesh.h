#pragma once
#include <array>
#include <vector>

#include "fem/common/Types.h"
#include "fem/mesh/Element.h"
#include "fem/mesh/Node.h"

namespace fem {

    struct Edge {
        std::array<index_t, 2> conn{};
        index_t physical_tag = 0;
    };

    class Mesh{
        public:
        std::vector<Node> nodes;
        std::vector<Element> elements;
        std::vector<Edge> boundary_edges;

        index_t num_nodes() const { return static_cast<index_t>(nodes.size()); }
        index_t num_elements() const { return static_cast<index_t>(elements.size()); }
        index_t num_dofs() const { return static_cast<index_t>(2 * nodes.size()); }
    };
}