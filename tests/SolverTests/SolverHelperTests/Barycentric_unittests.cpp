#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"
#include "DegenerateTetrahedronException.hpp"

namespace {
    std::vector<std::shared_ptr<Point>> unit_tetra_vertices()
    {
        return {
            std::make_shared<Point>(Point{0, 0, 0}),
            std::make_shared<Point>(Point{1, 0, 0}),
            std::make_shared<Point>(Point{0, 1, 0}),
            std::make_shared<Point>(Point{0, 0, 1})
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
}

TEST(Barycentric, GivenATetrahedronAndAPointAtEachVertex_WhenComputingBarycentric_ExpectUnitBarycentricCoordinates)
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

TEST(Barycentric, GivenATetrahedronAndAPointOnAnEdge_WhenComputingBarycentric_ExpectTwoNonzeroCoordinates)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point midpoint{0.5, 0, 0};

    expect_barycentric_near(tet, midpoint, {0.5, 0.5, 0, 0});
}

TEST(Barycentric, GivenATetrahedronAndAPointOnAFace_WhenComputingBarycentric_ExpectOneZeroCoordinate)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point face_point{1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0};

    expect_barycentric_near(
        tet, 
        face_point, 
        {0, 1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}
    );
}

TEST(Barycentric, GivenATetrahedronAndAnInteriorPoint_WhenComputingBarycentric_ExpectAllPositiveCoordinates)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point point{0.1, 0.2, 0.3};

    expect_barycentric_near(tet, point, {0.4, 0.1, 0.2, 0.3});
}

TEST(Barycentric, GivenATetrahedronAndAnExteriorPoint_WhenComputingBarycentric_ExpectANegativeCoordinate)
{
    Tetrahedron tet{unit_tetra_vertices()};
    Point outside_point{1.2, 0, 0};
    expect_barycentric_near(tet, outside_point, {-0.2, 1.2, 0, 0});
}

TEST(Barycentric, GivenATetrahedronWithReorderedVertices_WhenComputingBarycentric_ExpectCoordinatesInVertexOrder)
{
    auto vertices = unit_tetra_vertices();
    std::vector<std::shared_ptr<Point>> reordered{
        vertices[2], vertices[0], vertices[3], vertices[1]
    };
    Tetrahedron tet{reordered};
    Point point{0.2, 0.3, 0.4};

    expect_barycentric_near(tet, point, {0.3, 0.1, 0.4, 0.2});
}

TEST(Barycentric, GivenATranslatedAndScaledTetrahedron_WhenComputingBarycentric_ExpectSameCoordinates)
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

TEST(Barycentric, GivenADegenerateTetrahedron_WhenComputingBarycentric_ExpectDegenerateTetrahedronException)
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
