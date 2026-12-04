#ifndef SOLVERHELPERS
#define SOLVERHELPERS

#include "Tetrahedron.hpp"
#include "Point.hpp"
#include <Eigen/Dense>
#include <vector>

namespace SolverHelpers {
    std::vector<double> compute_barycentric(Tetrahedron& tet, Point& point);
    bool check_tet_encapsulates_point(Tetrahedron& tet, Point& point);
    Eigen::Vector3d point_to_eigen(Point& point);
    std::vector<double> multiply_vector_by_scalar(std::vector<double> vector, double scalar);
    std::map<std::shared_ptr<Point>, std::vector<double>> distribute_vector_across_tet_vertices(Tetrahedron& tet, Point& vectorPoint, std::vector<double> vector);
};

#endif