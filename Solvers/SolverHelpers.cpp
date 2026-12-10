#include "SolverHelpers.hpp"
#include "DegenerateTetrahedronException.hpp"
#include "StandardVectorMath.hpp"
#include "StandardVectorToEigenHelpers.hpp"
#include <array>
#include <vector>
#include <memory>
#include "UnboundedPointException.hpp"
#include "UnassignedConstraintException.hpp"
#include "OverlappingConstraintException.hpp"
#include "Eigen/SparseCholesky"


Eigen::Matrix3d SolverHelpers::compute_tet_edge_matrix(Tetrahedron &tet)
{
    Eigen::Matrix3d edgeMatrix;
    std::vector<std::shared_ptr<Point>> vertices = tet.get_vertices();
    Eigen::Vector3d x0 = StandardVectorToEigenHelpers::point_to_eigen(*vertices[0]);
    for (int i = 1; i < 4; ++i) {
        edgeMatrix.col(i - 1) = StandardVectorToEigenHelpers::point_to_eigen(*vertices[i]) - x0;
    }
    return edgeMatrix;
}

std::vector<double> SolverHelpers::compute_barycentric(Tetrahedron &tet, Point &point)
{
    Eigen::Matrix3d tetDistanceMatrix = compute_tet_edge_matrix(tet);
    std::vector<std::shared_ptr<Point>> vertices = tet.get_vertices();
    Eigen::Vector3d intialVertexVector = StandardVectorToEigenHelpers::point_to_eigen(*vertices[0]);
    Eigen::Vector3d pointLocationVector = StandardVectorToEigenHelpers::point_to_eigen(point) - intialVertexVector;
    Eigen::FullPivLU<Eigen::Matrix3d> luFactorization(tetDistanceMatrix);
    if (!luFactorization.isInvertible()) {
        throw DegenerateTetrahedronException("Degenerate Tetrahedron Detected!");
    }
    Eigen::Vector3d lambda123 = luFactorization.solve(pointLocationVector);
    double lambda0 = 1.0 - lambda123.sum();
    return std::vector<double> {lambda0, lambda123(0), lambda123(1), lambda123(2)};
}

bool SolverHelpers::check_tet_encapsulates_point(Tetrahedron& tet, Point& point)
{
    std::vector<double> barycentric = compute_barycentric(tet, point);
    for (double lambda : barycentric)
    {
        if (lambda < 0 || lambda > 1)
        {
            return false;
        }
    }
    return true;
}

bool SolverHelpers::check_mesh_encapsulates_point(Mesh& mesh, Point& point)
{
    for (Tetrahedron tet : mesh.get_all_tets())
    {
        if (check_tet_encapsulates_point(tet, point))
        {
            return true;
        }
    }
    return false;
}

Tetrahedron SolverHelpers::get_tetrahedron_encapsulating_point(Mesh& mesh, Point& point)
{
    std::vector<std::shared_ptr<TetrahedraCube>> tetCubes = mesh.get_tetrahedra_cubes();
    for (auto tetCube : tetCubes)
    {
        for (auto tet : tetCube->get_tetrahedra())
        {
            if (check_tet_encapsulates_point(tet, point))
            {
                return tet;
            }
        }
    }
    throw UnboundedPointException("Point not encapsulated by mesh!");
}

std::map<std::shared_ptr<Point>, std::vector<double>> SolverHelpers::distribute_vector_across_tet_vertices(Tetrahedron& tet, Point& vectorPoint, std::vector<double> vector)
{
    std::map<std::shared_ptr<Point>, std::vector<double>> distributedVectors;
    std::vector<double> lambdaVector = compute_barycentric(tet, vectorPoint);
    std::vector<std::shared_ptr<Point>> vertices = tet.get_vertices();
    for (int i = 0; i < vertices.size(); i++)
    {
        distributedVectors[vertices[i]] = StandardVectorMath::multiply_vector_by_scalar(vector, lambdaVector[i]); 
    }
    return distributedVectors;
}

Eigen::Matrix3d SolverHelpers::compute_tet_inverse_jacobain_transpose(Tetrahedron& tet)
{
    Eigen::Matrix3d edgeMatrix = compute_tet_edge_matrix(tet);
    Eigen::FullPivLU<Eigen::Matrix3d> lu(edgeMatrix.transpose());
    if (!lu.isInvertible()) {
        throw DegenerateTetrahedronException("Degenerate tetrahedron!");
    }
    return lu.solve(Eigen::Matrix3d::Identity());
}

