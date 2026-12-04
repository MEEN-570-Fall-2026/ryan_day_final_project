#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"
#include "DegenerateTetrahedronException.hpp"

std::vector<std::shared_ptr<Point>> unit_tetra_vertices()
{
    return {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{0, 1, 0}),
        std::make_shared<Point>(Point{0, 0, 1})
    };
}

std::vector<std::shared_ptr<Point>> make_test_tetra_vertices()
{
    return {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
}

void expect_barycentric_near(
    Tetrahedron& tet,
    Point& point,
    const std::vector<double>& expected)
{
    const auto actual = SolverHelpers::compute_barycentric(tet, point);

    ASSERT_EQ(actual.size(), expected.size());
    for (std::size_t i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(actual[i], expected[i], 1e-12) << "coordinate " << i;
    }
}

TEST(SolverHelpers, GivenATetrahedronAndAPointAtEachVertex_WhenComputingBarycentric_ExpectUnitBarycentricCoordinates)
{
    Tetrahedron tet{unit_tetra_vertices()};

    Point p0{0, 0, 0};
    Point p1{1, 0, 0};
    Point p2{0, 1, 0};
    Point p3{0, 0, 1};

    expect_barycentric_near(tet, p0, {1, 0, 0, 0});
    expect_barycentric_near(tet, p1, {0, 1, 0, 0});
    expect_barycentric_near(tet, p2, {0, 0, 1, 0});
    expect_barycentric_near(tet, p3, {0, 0, 0, 1});
}

TEST(SolverHelpers, GivenATetrahedronAndAPointOnAnEdge_WhenComputingBarycentric_ExpectTwoNonzeroCoordinates)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point midpoint{0.5, 0, 0};

    expect_barycentric_near(tet, midpoint, {0.5, 0.5, 0, 0});
}

TEST(SolverHelpers, GivenATetrahedronAndAPointOnAFace_WhenComputingBarycentric_ExpectOneZeroCoordinate)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point face_point{1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0};

    expect_barycentric_near(
        tet, 
        face_point, 
        {0, 1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}
    );
}

TEST(SolverHelpers, GivenATetrahedronAndAnInteriorPoint_WhenComputingBarycentric_ExpectAllPositiveCoordinates)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point point{0.1, 0.2, 0.3};

    expect_barycentric_near(tet, point, {0.4, 0.1, 0.2, 0.3});
}

TEST(SolverHelpers, GivenATetrahedronAndAnExteriorPoint_WhenComputingBarycentric_ExpectANegativeCoordinate)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point outside_point{1.2, 0, 0};
    expect_barycentric_near(tet, outside_point, {-0.2, 1.2, 0, 0});
}

TEST(SolverHelpers, GivenATetrahedronWithReorderedVertices_WhenComputingBarycentric_ExpectCoordinatesInVertexOrder)
{
    auto vertices = unit_tetra_vertices();
    std::vector<std::shared_ptr<Point>> reordered{
        vertices[2], vertices[0], vertices[3], vertices[1]
    };
    Tetrahedron tet{reordered};
    Point point{0.2, 0.3, 0.4};

    expect_barycentric_near(tet, point, {0.3, 0.1, 0.4, 0.2});
}

TEST(SolverHelpers, GivenATranslatedAndScaledTetrahedron_WhenComputingBarycentric_ExpectSameCoordinates)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(Point{2, -3, 5}),
        std::make_shared<Point>(Point{4, -3, 5}),
        std::make_shared<Point>(Point{2, 1, 5}),
        std::make_shared<Point>(Point{2, -3, 11})
    };
    Tetrahedron tet{vertices};
    Point point{2.4, -1.8, 7.4};

    expect_barycentric_near(tet, point, {0.1, 0.2, 0.3, 0.4});
}

TEST(SolverHelpers, GivenADegenerateTetrahedron_WhenComputingBarycentric_ExpectDegenerateTetrahedronException)
{
    std::vector<std::shared_ptr<Point>> coplanar_vertices{
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{0, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 0})
    };
    Tetrahedron tet{coplanar_vertices};
    Point point{0.25, 0.25, 0};

    EXPECT_THROW(SolverHelpers::compute_barycentric(tet, point), DegenerateTetrahedronException);
}

TEST(SolverHelpers, GivenATetrahedronAndAPoint_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.2};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAPoint_WhenChecnkingIfTetContainsPoint_ExpectNegativeContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point checkPoint{0, -0.1, 0};
    ASSERT_FALSE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAPointInVertices_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Point checkPoint{0, 0, 0};
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAPointAlongVertexVector_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.5};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAStrictlyInteriorPoint_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Tetrahedron tet{make_test_tetra_vertices()};
    Point checkPoint{0.75, 0.5, 0.25};

    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAPointOnEachFace_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Tetrahedron tet{make_test_tetra_vertices()};

    std::vector<Point> facePoints{
        Point{0.5, 0.5, 0.2},
        Point{1.0, 0.5, 0.25},
        Point{0.75, 0.5, 0.5},
        Point{0.8, 0.5, 0.0}
    };

    for (Point& checkPoint : facePoints) {
        EXPECT_TRUE(
            SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
    }
}

TEST(SolverHelpers, GivenATetrahedronAndAPointOnEachEdge_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Tetrahedron tet{make_test_tetra_vertices()};

    std::vector<Point> edgeMidpoints{
        Point{0.5, 0.0, 0.0},
        Point{0.5, 0.5, 0.0},
        Point{0.5, 0.5, 0.5},
        Point{1.0, 0.5, 0.0},
        Point{1.0, 0.5, 0.5},
        Point{1.0, 1.0, 0.5}
    };

    for (Point& checkPoint : edgeMidpoints) {
        EXPECT_TRUE(
            SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
    }
}

TEST(SolverHelpers, GivenATetrahedronAndAPointAtEachVertex_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Tetrahedron tet{make_test_tetra_vertices()};

    std::vector<Point> vertices{
        Point{0, 0, 0},
        Point{1, 0, 0},
        Point{1, 1, 0},
        Point{1, 1, 1}
    };

    for (Point& checkPoint : vertices) {
        EXPECT_TRUE(
            SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
    }
}

TEST(SolverHelpers, GivenATetrahedronAndPointsOutsideAcrossEachFace_WhenCheckingIfTetContainsPoint_ExpectNegativeContainCheck)
{
    Tetrahedron tet{make_test_tetra_vertices()};

    std::vector<Point> outsidePoints{
        Point{1.1, 0.0, 0.0},
        Point{0.5, 0.6, 0.2},
        Point{0.5, 0.1, 0.2},
        Point{0.5, 0.1, -0.1}
    };
}

void expect_distributed_vectors_near(
    const std::vector<std::shared_ptr<Point>>& vertices,
    const std::map<std::shared_ptr<Point>, std::vector<double>>& actual,
    const std::vector<std::vector<double>>& expected)
{
    ASSERT_EQ(actual.size(), vertices.size());
    ASSERT_EQ(expected.size(), vertices.size());

    for (std::size_t vertexIndex = 0; vertexIndex < vertices.size(); ++vertexIndex) {
        auto result = actual.find(vertices[vertexIndex]);
        ASSERT_NE(result, actual.end()) << "Missing result for vertex " << vertexIndex;
        ASSERT_EQ(result->second.size(), expected[vertexIndex].size());

        for (std::size_t component = 0; component < expected[vertexIndex].size(); ++component) {
            EXPECT_NEAR(result->second[component], expected[vertexIndex][component], 1e-12)
                << "vertex " << vertexIndex << ", component " << component;
        }
    }
}

TEST(SolverHelpers, GivenATetrahedronAndAForceVectorAtAnEdge_WhenDistributingForceVector_ExpectBarycentricDistribution)
{
    auto vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point vectorPoint{0.5, 0.5, 0.5};
    std::vector<double> forceVector{1, 1, 1};

    auto distributed = SolverHelpers::distribute_vector_across_tet_vertices(
        tet, vectorPoint, forceVector);

    expect_distributed_vectors_near(vertices, distributed, {
        {0.5, 0.5, 0.5},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.5, 0.5, 0.5}
    });
}

TEST(SolverHelpers, GivenATetrahedronAndAForceVectorAtAVertex_WhenDistributingForceVector_ExpectEntireVectorAtThatVertex)
{
    auto vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point vectorPoint{1, 0, 0};
    std::vector<double> forceVector{2, -3, 4};

    auto distributed = SolverHelpers::distribute_vector_across_tet_vertices(
        tet, vectorPoint, forceVector);

    expect_distributed_vectors_near(vertices, distributed, {
        {0.0, 0.0, 0.0},
        {2.0, -3.0, 4.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    });
}

TEST(SolverHelpers, GivenATetrahedronAndAForceVectorAtAnInteriorPoint_WhenDistributingForceVector_ExpectCorrectComponentWeights)
{
    auto vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point vectorPoint{0.75, 0.5, 0.25};
    std::vector<double> forceVector{4, -2, 8};

    auto distributed = SolverHelpers::distribute_vector_across_tet_vertices(
        tet, vectorPoint, forceVector);

    expect_distributed_vectors_near(vertices, distributed, {
        {1.0, -0.5, 2.0},
        {1.0, -0.5, 2.0},
        {1.0, -0.5, 2.0},
        {1.0, -0.5, 2.0}
    });
}

TEST(SolverHelpers, GivenATetrahedronAndAForceVectorOnAFace_WhenDistributingForceVector_ExpectZeroWeightAtOppositeVertex)
{
    auto vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point vectorPoint{1.0, 0.8, 0.5};
    std::vector<double> forceVector{3, -6, 9};

    auto distributed = SolverHelpers::distribute_vector_across_tet_vertices(
        tet, vectorPoint, forceVector);

    expect_distributed_vectors_near(vertices, distributed, {
        {0.0, 0.0, 0.0},
        {0.6, -1.2, 1.8},
        {0.9, -1.8, 2.7},
        {1.5, -3.0, 4.5}
    });
}

TEST(SolverHelpers, GivenATetrahedronAndAZeroForceVector_WhenDistributingForceVector_ExpectZeroVectorsAtAllVertices)
{
    auto vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point vectorPoint{0.75, 0.5, 0.25};
    std::vector<double> forceVector{0, 0, 0};

    auto distributed = SolverHelpers::distribute_vector_across_tet_vertices(
        tet, vectorPoint, forceVector);

    expect_distributed_vectors_near(vertices, distributed, {
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    });
}

TEST(SolverHelpers, GivenATetrahedronAndAForceVector_WhenDistributingForceVector_ExpectDistributedVectorsToSumToInput)
{
    auto vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point vectorPoint{0.75, 0.5, 0.25};
    std::vector<double> forceVector{4, -2, 8};

    auto distributed = SolverHelpers::distribute_vector_across_tet_vertices(
        tet, vectorPoint, forceVector);

    ASSERT_EQ(distributed.size(), vertices.size());

    for (std::size_t component = 0; component < forceVector.size(); ++component) {
        double sum = 0.0;
        for (const auto& vertex : vertices) {
            auto result = distributed.find(vertex);
            ASSERT_NE(result, distributed.end());
            ASSERT_GT(result->second.size(), component);
            sum += result->second[component];
        }

        EXPECT_NEAR(sum, forceVector[component], 1e-12)
            << "component " << component;
    }
}