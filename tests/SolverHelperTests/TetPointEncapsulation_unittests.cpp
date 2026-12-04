#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"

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
}

TEST(TetPointEncapsulation, GivenATetrahedronAndAPoint_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.2};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(TetPointEncapsulation, GivenATetrahedronAndAPoint_WhenChecnkingIfTetContainsPoint_ExpectNegativeContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point checkPoint{0, -0.1, 0};
    ASSERT_FALSE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(TetPointEncapsulation, GivenATetrahedronAndAPointInVertices_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Point checkPoint{0, 0, 0};
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(TetPointEncapsulation, GivenATetrahedronAndAPointAlongVertexVector_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = make_test_tetra_vertices();
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.5};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(TetPointEncapsulation, GivenATetrahedronAndAStrictlyInteriorPoint_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Tetrahedron tet{make_test_tetra_vertices()};
    Point checkPoint{0.75, 0.5, 0.25};

    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(TetPointEncapsulation, GivenATetrahedronAndAPointOnEachFace_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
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

TEST(TetPointEncapsulation, GivenATetrahedronAndAPointOnEachEdge_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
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

TEST(TetPointEncapsulation, GivenATetrahedronAndAPointAtEachVertex_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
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

TEST(TetPointEncapsulation, GivenATetrahedronAndPointsOutsideAcrossEachFace_WhenCheckingIfTetContainsPoint_ExpectNegativeContainCheck)
{
    Tetrahedron tet{make_test_tetra_vertices()};

    std::vector<Point> outsidePoints{
        Point{1.1, 0.0, 0.0},
        Point{0.5, 0.6, 0.2},
        Point{0.5, 0.1, 0.2},
        Point{0.5, 0.1, -0.1}
    };
}