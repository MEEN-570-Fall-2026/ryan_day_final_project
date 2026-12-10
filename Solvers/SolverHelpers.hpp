#ifndef SOLVERHELPERS
#define SOLVERHELPERS

#include "Tetrahedron.hpp"
#include "Point.hpp"
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include <vector>
#include "materials/IsotropicMaterial.hpp"
#include "Mesh.hpp"
#include "loads/PointLoad.hpp"
#include "constraints/structural/StructuralPointConstraint.hpp"

namespace SolverHelpers {
    Eigen::Matrix3d compute_tet_edge_matrix(Tetrahedron& tet);
    std::vector<double> compute_barycentric(Tetrahedron& tet, Point& point);
    bool check_tet_encapsulates_point(Tetrahedron& tet, Point& point);
    bool check_mesh_encapsulates_point(Mesh& mesh, Point& point);
    Tetrahedron get_tetrahedron_encapsulating_point(Mesh& mesh, Point& point);
    std::map<std::shared_ptr<Point>, std::vector<double>> distribute_vector_across_tet_vertices(Tetrahedron& tet, Point& vectorPoint, std::vector<double> vector);
    Eigen::Matrix3d compute_tet_inverse_jacobain_transpose(Tetrahedron& tet);
};

#endif