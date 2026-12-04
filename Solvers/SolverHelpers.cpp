#include "SolverHelpers.hpp"
#include "DegenerateTetrahedronException.hpp"


std::vector<double> SolverHelpers::compute_barycentric(Tetrahedron &tet, Point &point)
{
    Eigen::Matrix3d tetDistanceMatrix;
    std::vector<std::shared_ptr<Point>> vertices = tet.get_vertices();
    Eigen::Vector3d intialVertexVector = point_to_eigen(*vertices[0]);
    for (int i = 1; i < vertices.size(); i++)
    {
        tetDistanceMatrix.col(i-1) = point_to_eigen(*vertices[i]) - intialVertexVector;
    }
    Eigen::Vector3d pointLocationVector = point_to_eigen(point) - intialVertexVector;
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

Eigen::Vector3d SolverHelpers::point_to_eigen(Point& point)
{
    return Eigen::Vector3d(point.x(), point.y(), point.z());
}

std::vector<double> SolverHelpers::multiply_vector_by_scalar(std::vector<double> vector, double scalar)
{
    for (int i = 0; i < vector.size(); i++)
    {
        vector[i] = vector[i] * scalar;
    }
    return vector;
}

std::map<std::shared_ptr<Point>, std::vector<double>> SolverHelpers::distribute_vector_across_tet_vertices(Tetrahedron& tet, Point& vectorPoint, std::vector<double> vector)
{
    std::map<std::shared_ptr<Point>, std::vector<double>> distributedVectors;
    std::vector<double> lambdaVector = compute_barycentric(tet, vectorPoint);
    std::vector<std::shared_ptr<Point>> vertices = tet.get_vertices();
    for (int i = 0; i < vertices.size(); i++)
    {
        distributedVectors[vertices[i]] = multiply_vector_by_scalar(vector, lambdaVector[i]); 
    }
    return distributedVectors;
}
