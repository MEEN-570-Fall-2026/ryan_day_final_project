#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"

TEST(StrainDisplacementMatrix, GivenAUnitTetrahedron_WhenComputingStrainDisplacementMatrix_ExpectCorrectMatrix)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{0, 1, 0}),
        std::make_shared<Point>(Point{0, 0, 1})
    };
    Tetrahedron tet{vertices};

    Tetrahedron element{tet};
    Eigen::Matrix<double, 6, 12> actualMatrix = SolverHelpers::compute_strain_displacement_matrix(tet);

    Eigen::Matrix<double, 6, 12> expectedMatrix;
    expectedMatrix <<
        -1,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,
         0, -1,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,
         0,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  1,
        -1, -1,  0,  0,  1,  0,  1,  0,  0,  0,  0,  0,
         0, -1, -1,  0,  0,  0,  0,  0,  1,  0,  1,  0,
        -1,  0, -1,  0,  0,  1,  0,  0,  0,  1,  0,  0;

    for (int row = 0; row < 6; ++row)
    {
        for (int col = 0; col < 12; ++col)
        {
            EXPECT_NEAR(actualMatrix(row, col), expectedMatrix(row, col), 1e-12);
        }
    }
}