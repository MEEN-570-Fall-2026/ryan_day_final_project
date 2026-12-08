#include "gtest/gtest.h"
#include <Eigen/Dense>
#include <Eigen/Sparse>

TEST(FreeDisplacements, GivenSmallReducedSystem_WhenSolving_ExpectKnownDisplacements)
{
    Eigen::Matrix2d denseFreeStiffnessMatrix;
    denseFreeStiffnessMatrix << 4.0, 1.0,
                1.0, 3.0;

    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseFreeStiffnessMatrix.sparseView();

    Eigen::VectorXd reducedForce(2);
    reducedForce << 1.0, 2.0;

    const Eigen::VectorXd actual = SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_NEAR(actual[0], 1.0 / 11.0, 1e-12);
    EXPECT_NEAR(actual[1], 7.0 / 11.0, 1e-12);
    EXPECT_NEAR((freeStiffnessMatrix * actual - reducedForce).norm(), 0.0, 1e-12);
}