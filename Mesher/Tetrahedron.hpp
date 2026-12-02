#ifndef TETRAHEDRON
#define TETRAHEDRON

#include <vector>
#include <unordered_map>
#include <memory>
#include "Point.hpp"
#include <Eigen/Dense>
#include <map>


class Tetrahedron
{
    using PointPtr = std::shared_ptr<Point>;

    public:
        Tetrahedron(std::vector<PointPtr> vertices);
        std::vector<std::shared_ptr<Point>> get_vertex_connections(int vertex_index);
        std::vector<std::shared_ptr<Point>> get_vertices() const;
        bool contains(Point& point);
        std::map<std::shared_ptr<Point>, std::vector<double>> get_distributed_vector(Point& point, std::vector<double> vector);

    private:
        std::vector<PointPtr> vertices;
        void set_vertex_connections();
        std::unordered_map<int, std::vector<int>> vertexConnections;
        std::vector<double> compute_barycentric(Point& nonVertexPoint);
        Eigen::Vector3d point_to_eigen(Point& point);
        std::vector<double> multiply_vector_by_scalar(std::vector<double> vector, double scalar);

};

#endif