#ifndef SOLVERHELPERS
#define SOLVERHELPERS

#include "Tetrahedron.hpp"
#include "Point.hpp"
#include <Eigen/Dense>
#include <vector>

namespace SolverHelpers {
    std::vector<double> compute_barycentric(Tetrahedron& tet, Point& point);
    bool check_tet_encapsulates_point(Tetrahedron& tet, Point& point);
    std::map<std::shared_ptr<Point>, std::vector<double>> distribute_vector_across_tet_vertices(Tetrahedron& tet, Point& vectorPoint, std::vector<double> vector);
    Eigen::Matrix<double, 6, 12> compute_strain_displacement_matrix(Tetrahedron& tet);
};

#endif