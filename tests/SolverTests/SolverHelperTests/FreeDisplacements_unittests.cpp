#include "gtest/gtest.h"
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include "SolverHelpers.hpp"

TEST(FreeDisplacements, GivenSmallReducedSystem_WhenSolving_ExpectKnownDisplacements)
{
    Eigen::Matrix2d denseFreeStiffnessMatrix;
    denseFreeStiffnessMatrix << 
        4.0, 1.0,
        1.0, 3.0;

    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseFreeStiffnessMatrix.sparseView();

    Eigen::VectorXd reducedForce(2);
    reducedForce << 1.0, 2.0;

    Eigen::VectorXd actual = SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_NEAR(actual[0], 1.0 / 11.0, 1e-12);
    EXPECT_NEAR(actual[1], 7.0 / 11.0, 1e-12);
    EXPECT_NEAR((freeStiffnessMatrix * actual - reducedForce).norm(), 0.0, 1e-12);
}

TEST(FreeDisplacements, GivenSingleFreeDof_WhenSolving_ExpectScalarSolution)
{
    Eigen::Matrix<double, 1, 1> denseK;
    denseK << 5.0;
    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseK.sparseView();

    Eigen::VectorXd reducedForce(1);
    reducedForce << 10.0;

    Eigen::VectorXd actual = SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

    ASSERT_EQ(actual.size(), 1);
    EXPECT_NEAR(actual[0], 2.0, 1e-12);
}

TEST(FreeDisplacements, GivenZeroReducedForce_WhenSolving_ExpectZeroDisplacements)
{
    Eigen::Matrix2d denseK;
    denseK << 4.0, 1.0,
              1.0, 3.0;
    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseK.sparseView();

    Eigen::VectorXd reducedForce = Eigen::VectorXd::Zero(2);

    Eigen::VectorXd actual = SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_NEAR(actual[0], 0.0, 1e-12);
    EXPECT_NEAR(actual[1], 0.0, 1e-12);
}

TEST(FreeDisplacements, GivenThreeDofSystem_WhenSolving_ExpectKnownDisplacements)
{
    Eigen::Matrix3d denseK;
    denseK << 6.0, 2.0, 1.0,
              2.0, 5.0, 2.0,
              1.0, 2.0, 4.0;
    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseK.sparseView();

    Eigen::VectorXd reducedForce(3);
    reducedForce << 2.5, -7.0, -1.0;

    Eigen::VectorXd actual = SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

    ASSERT_EQ(actual.size(), 3);
    EXPECT_NEAR(actual[0], 1.0, 1e-12);
    EXPECT_NEAR(actual[1], -2.0, 1e-12);
    EXPECT_NEAR(actual[2], 0.5, 1e-12);
    EXPECT_NEAR((freeStiffnessMatrix * actual - reducedForce).norm(), 0.0, 1e-12);
}

TEST(FreeDisplacements, GivenNoFreeDofs_WhenSolving_ExpectEmptyDisplacementVector)
{
    Eigen::SparseMatrix<double> freeStiffnessMatrix(0, 0);
    Eigen::VectorXd reducedForce(0);

    Eigen::VectorXd actual =SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

    EXPECT_EQ(actual.size(), 0);
}

TEST(FreeDisplacements, GivenForceVectorWithWrongSize_WhenSolving_ExpectInvalidArgument)
{
    Eigen::Matrix2d denseK;
    denseK << 4.0, 1.0,
              1.0, 3.0;
    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseK.sparseView();

    Eigen::VectorXd reducedForce(1);
    reducedForce << 2.0;

    EXPECT_THROW(SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce), std::invalid_argument);
}

TEST(FreeDisplacements, GivenSingularStiffnessMatrix_WhenSolving_ExpectRuntimeError)
{
    Eigen::Matrix2d denseK;
    denseK << 1.0, 2.0,
              2.0, 4.0;
    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseK.sparseView();

    Eigen::VectorXd reducedForce(2);
    reducedForce << 1.0, 2.0;

    EXPECT_THROW(SolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce), std::runtime_error);
}