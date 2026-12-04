#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"

TEST(SolverHelpers, GivenATetrahedronAndAPointEncapsulatedByTet_WhenComputingBarycentric_ExpectCorrectBarycentricComputed) {
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point point{0.5, 0.5, 0.5};

    std::vector<double> computedBarycentric = SolverHelpers::compute_barycentric(tet, point);

    std::vector<double> expectedBarycentric = {0.5, 0, 0, 0.5};
    
    ASSERT_EQ(computedBarycentric, expectedBarycentric);
}

TEST(SolverHelpers, GivenATetrahedronAndAPoint_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.2};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAPoint_WhenChecnkingIfTetContainsPoint_ExpectNegativeContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point checkPoint{0, -0.1, 0};
    ASSERT_FALSE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAPointInVertices_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    Point checkPoint{0, 0, 0};
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(checkPoint),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAPointAlongVertexVector_WhenCheckingIfTetContainsPoint_ExpectPositiveContainCheck)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{1, 1, 0}),
        std::make_shared<Point>(Point{1, 1, 1})
    };
    Tetrahedron tet{vertices};
    Point checkPoint{0.5, 0.5, 0.5};
    ASSERT_TRUE(SolverHelpers::check_tet_encapsulates_point(tet, checkPoint));
}

TEST(SolverHelpers, GivenATetrahedronAndAForceVector_WhenDistributingForceVector_ExpectCorrectBarycentricComputed)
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
    std::map<std::shared_ptr<Point>, std::vector<double>> distributedVectors = SolverHelpers::distribute_vector_across_tet_vertices(tet, vectorPoint, unaryVector);
    for (int i = 0; i < distributedVectors[vertices[0]].size(); i++)
    {
        ASSERT_EQ(distributedVectors[vertices[0]][i], 0.5);
        ASSERT_EQ(distributedVectors[vertices[1]][i], 0);
        ASSERT_EQ(distributedVectors[vertices[2]][i], 0);
        ASSERT_EQ(distributedVectors[vertices[3]][i], 0.5);
    }
    
}