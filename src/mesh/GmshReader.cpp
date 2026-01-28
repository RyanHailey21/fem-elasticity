#include "fem/mesh/GmshReader.h"

#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "fem/common/Utilities.h"
#include "fem/mesh/Mesh.h"

namespace fem {
    using utils::ensure;

void GmshReader::read(const std::string& path, Mesh& mesh) {
  std::ifstream in(path);
  ensure(in.good(), "Failed to open msh file: " + path);

  mesh.nodes.clear();
  mesh.elements.clear();
  mesh.boundary_edges.clear();

  std::string line;

  // Gmsh node ids are often 1-based and may not be contiguous.
  // We'll map gmsh_id -> 0-based internal index.
  std::unordered_map<index_t, index_t> node_id_to_index;

  while (std::getline(in, line)) {
    if (line == "$Nodes") {
      std::getline(in, line);
      int num_nodes = std::stoi(line);
      ensure(num_nodes > 0, "No nodes in msh file.");

      mesh.nodes.reserve(static_cast<size_t>(num_nodes));

      for (int i = 0; i < num_nodes; ++i) {
        std::getline(in, line);
        std::istringstream iss(line);

        index_t id = 0;
        real_t x = 0.0, y = 0.0, z = 0.0;
        iss >> id >> x >> y >> z;

        ensure(id > 0, "Gmsh node id must be positive.");
        index_t idx = static_cast<index_t>(mesh.nodes.size());
        node_id_to_index[id] = idx;

        Node n;
        n.x = {x, y};
        mesh.nodes.push_back(n);
      }

      // Consume $EndNodes
      std::getline(in, line);
      ensure(line == "$EndNodes", "Expected $EndNodes.");

    } else if (line == "$Elements") {
      std::getline(in, line);
      int num_elems = std::stoi(line);

      for (int i = 0; i < num_elems; ++i) {
        std::getline(in, line);
        std::istringstream iss(line);

        int elem_id = 0;
        int elem_type = 0;
        int num_tags = 0;
        iss >> elem_id >> elem_type >> num_tags;

        // tags: first tag is typically "physical group"
        index_t physical = 0;
        for (int t = 0; t < num_tags; ++t) {
          int tag_val = 0;
          iss >> tag_val;
          if (t == 0) physical = static_cast<index_t>(tag_val);
        }

        // Gmsh element types (v2):
        // 1 = 2-node line
        // 2 = 3-node triangle
        if (elem_type == 1) {
          index_t n1_id = 0, n2_id = 0;
          iss >> n1_id >> n2_id;

          ensure(node_id_to_index.count(n1_id) && node_id_to_index.count(n2_id),
                 "Line element references unknown node id.");

          Edge e;
          e.conn = {node_id_to_index[n1_id], node_id_to_index[n2_id]};
          e.physical_tag = physical;
          mesh.boundary_edges.push_back(e);

        } else if (elem_type == 2) {
          index_t n1_id = 0, n2_id = 0, n3_id = 0;
          iss >> n1_id >> n2_id >> n3_id;

          ensure(node_id_to_index.count(n1_id) && node_id_to_index.count(n2_id) &&
                     node_id_to_index.count(n3_id),
                 "Triangle element references unknown node id.");

          Element e;
          e.conn = {node_id_to_index[n1_id], node_id_to_index[n2_id], node_id_to_index[n3_id]};
          e.physical_tag = physical;
          mesh.elements.push_back(e);
        }
      }

      // Consume $EndElements
      std::getline(in, line);
      ensure(line == "$EndElements", "Expected $EndElements.");
    }
  }

  ensure(mesh.nodes.size() > 0, "Mesh loaded but has 0 nodes.");
  ensure(mesh.elements.size() > 0, "Mesh loaded but has 0 triangle elements.");
}

} // namespace fem
