#include "Tetrahedron.hpp"
#include "DegenerateTetrahedronException.hpp"
#include "StandardVectorToEigenHelpers.hpp"

Tetrahedron::Tetrahedron(std::vector<PointPtr> vertices) : vertices{vertices}
{
    set_vertex_connections();
    volume = compute_volume();
}

void Tetrahedron::set_vertex_connections()
{
    for (int i = 0; i < vertices.size(); i++)
    {
        vertexConnections[i] = {};
        for (int j = 0; j < vertices.size(); j++)
        {
            if (j != i)
            {
                vertexConnections[i].push_back(j);
            }
        }
        
    }
}

std::vector<std::shared_ptr<Point>> Tetrahedron::get_vertex_connections(int vertex_index)
{
    std::vector<int> connectionIndices = vertexConnections[vertex_index];
    std::vector<PointPtr> connectionPtrs;
    for (int index : connectionIndices)
    {
        connectionPtrs.push_back(vertices[index]);
    }
    return connectionPtrs;
}

std::vector<std::shared_ptr<Point>> Tetrahedron::get_vertices() const
{
    return vertices;
}

double Tetrahedron::get_volume() const
{
    return volume;
}

double Tetrahedron::compute_volume()
{
    Eigen::Matrix3d edgeMatrix;
    const Eigen::Vector3d& x0 = StandardVectorToEigenHelpers::point_to_eigen(*vertices[0]);
    for (int i = 1; i < vertices.size(); i++)
    {
        edgeMatrix.col(i - 1) = StandardVectorToEigenHelpers::point_to_eigen(*vertices[i]) - x0;
    }
    return std::abs(edgeMatrix.determinant()) / 6.0;
}


