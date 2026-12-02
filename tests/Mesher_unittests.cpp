#include "gtest/gtest.h"
#include "primitives3d/Cube.hpp"
#include "Mesher.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"
#include "TetrahedraCube.hpp"
#include <unordered_set>
#include <memory>


bool tet_vertex_links_to_other_vertices(Tetrahedron& tet, std::vector<std::shared_ptr<Point>>& vertices, int vertex_index)
{
    std::vector<std::shared_ptr<Point>> vertexConnections = tet.get_vertex_connections(vertex_index);
    for (int i = 0; i < vertices.size(); i++)
    {
        if (i == vertex_index)
        {
            continue;
        }
        bool containsVertex = false;
        for (auto vertexConnection : vertexConnections)
        {
            if (vertexConnection == vertices[i])
            {
                containsVertex = true;
                break;
            }
        }
        if (containsVertex == false)
        {
            return false;
        }
    }
    return true;
}


TEST(Mesher, GivenFourPoints_WhenCreatingTetrahedron_ExpectPointsLinkedCorrectly)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    for (int i = 0; i < vertices.size(); i++)
    {
        ASSERT_TRUE(tet_vertex_links_to_other_vertices(tet, vertices, i));
    }
}


bool tet_vertices_match_expected_vertex_indices(std::vector<std::shared_ptr<Point>>& vertices, std::unordered_set<int> tetVertexIndices, std::vector<Tetrahedron> tetrahedra)
{
    for (Tetrahedron tet : tetrahedra)
    {
        bool equalVertices = true;
        for (auto tetVertexPointer : tet.get_vertices())
        {
            bool vertexFound = false;
            for (int index : tetVertexIndices)
            {
                if (tetVertexPointer == vertices[index])
                {
                    vertexFound = true;
                }
            }
            if (!vertexFound)
            {
                equalVertices = false;
            }
        }
        if (equalVertices)
        {
            return true;
        }
    }
    return false;
}


TEST(Mesher, GivenCubeVertices_WhenCreatingTetrahedraCube_ExpectSixTetrahedraCreatedCorrectly)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{0, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{0, 0, 1}),
        std::make_shared<Point>(Point{1, 0, 1}),
        std::make_shared<Point>(Point{0, 1, 1}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    std::vector<std::unordered_set<int>> expectedTetsVertexIndices {
        {0, 1, 3, 7},
        {0, 1, 5, 7},
        {0, 2, 3, 7},
        {0, 2, 6, 7},
        {0, 4, 5, 7},
        {0, 4, 6, 7}
    };
    TetrahedraCube tetCube{vertices};
    std::vector<Tetrahedron> tetrahedra = tetCube.get_tetrahedra();
    for (auto tetVertexIndices : expectedTetsVertexIndices)
    {
        ASSERT_TRUE(tet_vertices_match_expected_vertex_indices(vertices, tetVertexIndices, tetrahedra));
    }
}


TEST(Mesher, GivenRectangularCubeVertices_WhenCreatingTetrahedraCube_ExpectSixTetrahedraCreatedCorrectly)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{2.2, 0, 0}),
        std::make_shared<Point>(Point{0, 7.8, 0}),
        std::make_shared<Point>(Point{2.2, 7.8, 0}),
        std::make_shared<Point>(Point{0, 0, 10}),
        std::make_shared<Point>(Point{2.2, 0, 10}),
        std::make_shared<Point>(Point{0, 7.8, 10}),
        std::make_shared<Point>(Point{2.2, 7.8, 10})
    };
    std::vector<std::unordered_set<int>> expectedTetsVertexIndices {
        {0, 1, 3, 7},
        {0, 1, 5, 7},
        {0, 2, 3, 7},
        {0, 2, 6, 7},
        {0, 4, 5, 7},
        {0, 4, 6, 7}
    };
    TetrahedraCube tetCube{vertices};
    std::vector<Tetrahedron> tetrahedra = tetCube.get_tetrahedra();
    ASSERT_EQ(tetrahedra.size(), 6);
    for (auto tetVertexIndices : expectedTetsVertexIndices)
    {
        ASSERT_TRUE(tet_vertices_match_expected_vertex_indices(vertices, tetVertexIndices, tetrahedra));
    }
}


TEST(Mesher, GivenAnEqualMeshGridToCubeSize_WhenMeshing_ExpectSingleTetrahedraCube)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    Mesh mesh = *mesher.create_mesh(cube, 1, 1, 1).get();

    std::vector<std::shared_ptr<TetrahedraCube>> tetCubes = mesh.get_tetrahedra_cubes();
    ASSERT_EQ(tetCubes.size(), 1);
}


TEST(Mesher, GivenASmallerMeshGridThanCubeSize_WhenMeshing_ExpectMultiplpeTetrahedraCubes)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    Mesh mesh = *mesher.create_mesh(cube, 0.5, 0.5, 0.5).get();

    std::vector<std::shared_ptr<TetrahedraCube>> tetCubes = mesh.get_tetrahedra_cubes();
    ASSERT_EQ(tetCubes.size(), 8);
}


bool tet_cube_is_in_object_bounds(TetrahedraCube& tetCube, Object3d& object)
{
    const auto objectVertices = object.get_vertices();
    if (objectVertices.empty())
    {
        return false;
    }
    double minX = objectVertices[0].x();
    double maxX = minX;
    double minY = objectVertices[0].y();
    double maxY = minY;
    double minZ = objectVertices[0].z();
    double maxZ = minZ;
    for (const Point& point : objectVertices)
    {
        minX = std::min(minX, point.x());
        maxX = std::max(maxX, point.x());
        minY = std::min(minY, point.y());
        maxY = std::max(maxY, point.y());
        minZ = std::min(minZ, point.z());
        maxZ = std::max(maxZ, point.z());
    }
    constexpr double tolerance = 1e-9;
    for (const Tetrahedron& tet : tetCube.get_tetrahedra())
    {
        for (const auto& point : tet.get_vertices())
        {
            if (!point ||
                point->x() < minX - tolerance || point->x() > maxX + tolerance ||
                point->y() < minY - tolerance || point->y() > maxY + tolerance ||
                point->z() < minZ - tolerance || point->z() > maxZ + tolerance)
            {
                return false;
            }
        }
    }
    return true;
}


TEST(Mesher, GivenANonDivisibleMeshSize_WhenMeshing_ExpectMeshCubeSizeShrinksToFallInBounds)
{
    Cube cube{5.0, 5.0, 5.0};
    Mesher mesher;
    Mesh mesh = *mesher.create_mesh(cube, 2, 2, 2).get();

    std::vector<std::shared_ptr<TetrahedraCube>> tetCubes = mesh.get_tetrahedra_cubes();
    ASSERT_EQ(tetCubes.size(), 27);
    for (auto tetCubePtr : tetCubes)
    {
        ASSERT_TRUE(tet_cube_is_in_object_bounds(*tetCubePtr, cube));
    }
}


TEST(Mesher, GivenAMeshAndAPoint_WhenFindingClosestNode_ExpectCorrectClosestNodeFound)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    Mesh mesh = *mesher.create_mesh(cube, 1, 1, 1).get();
    Point testPoint = Point(0.45, -0.45, 0.45);
    std::shared_ptr<Point> closestNode = mesh.get_closest_node(testPoint);
    Point expectedNode = Point(0.5, -0.5, 0.5);

    ASSERT_EQ(expectedNode, *closestNode);
}

TEST(Mesher, GivenATetrahedronAndAPoint_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.2};
    ASSERT_TRUE(tet.contains(checkPoint));
}

TEST(Mesher, GivenATetrahedronAndAPoint_WhenChecnkingIfTetContainsPoint_ExpectNegativeContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point checkPoint{0, -0.1, 0};
    ASSERT_FALSE(tet.contains(checkPoint));
}

TEST(Mesher, GivenATetrahedronAndAPointInVertices_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Point checkPoint{0, 0, 0};
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(checkPoint),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    ASSERT_TRUE(tet.contains(checkPoint));
}

TEST(Mesher, GivenATetrahedronAndAPointAlongVertexVector_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.5};
    ASSERT_TRUE(tet.contains(checkPoint));
}

TEST(Mesher, GivenATetrahedronAndAForceVector_WhenDistributingForceVector_ExpectCorrectBarycentricComputed)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point vectorPoint{0.5, 0.5, 0.5};
    std::vector<double> unaryVector{1, 1, 1};
    std::map<std::shared_ptr<Point>, std::vector<double>> distributedVectors = tet.get_distributed_vector(vectorPoint, unaryVector);
    ASSERT_EQ(distributedVectors[vertices[0]][0], 0.5);
    ASSERT_EQ(distributedVectors[vertices[1]][0], 0);
    ASSERT_EQ(distributedVectors[vertices[2]][0], 0);
    ASSERT_EQ(distributedVectors[vertices[3]][0], 0.5);
}