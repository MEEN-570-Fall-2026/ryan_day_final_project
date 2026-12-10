#include "gtest/gtest.h"
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include "StructuralSolverHelpers.hpp"

namespace
{
    Eigen::SparseMatrix<double> makeTestGlobalStiffness()
    {
        Eigen::Matrix4d dense;
        dense << 10.0, 1.0, 2.0, 3.0,
                  1.0, 20.0, 4.0, 0.0,
                  2.0, 4.0, 30.0, 5.0,
                  3.0, 0.0, 5.0, 40.0;

        return dense.sparseView();
    }

    Eigen::SparseMatrix<double> makeReducedForceTestMatrix()
    {
        Eigen::Matrix3d dense;
        dense << 4.0, 1.0, 2.0,
                 1.0, 3.0, 4.0,
                 2.0, 4.0, 5.0;
        return dense.sparseView();
    }
}

TEST(FreeStiffnessMatrix, GivenFreeDofList_WhenCreatingKff_ExpectFreeRowsAndColumns)
{
    Eigen::Matrix4d fullStiffness;
    fullStiffness << 10.0, 1.0, 2.0, 3.0,
               1.0, 20.0, 4.0, 0.0,
               2.0, 4.0, 30.0, 5.0,
               3.0, 0.0, 5.0, 40.0;

    Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();
    std::vector<int> freeDofs{0, 2, 3};

    Eigen::SparseMatrix<double> actual = StructuralSolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

    Eigen::Matrix3d expected;
    expected << 10.0,  2.0,  3.0,
                 2.0, 30.0,  5.0,
                 3.0,  5.0, 40.0;

    ASSERT_EQ(actual.rows(), 3);
    ASSERT_EQ(actual.cols(), 3);
    EXPECT_TRUE(Eigen::Matrix3d(actual).isApprox(expected, 1e-12));
}

TEST(FreeStiffnessMatrix, GivenAllDofsFree_WhenCreatingKff_ExpectOriginalMatrix)
{
    auto globalStiffness = makeTestGlobalStiffness();
    std::vector<int> freeDofs{0, 1, 2, 3};

    auto actual = StructuralSolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

    ASSERT_EQ(actual.rows(), 4);
    ASSERT_EQ(actual.cols(), 4);
    EXPECT_TRUE(Eigen::Matrix4d(actual).isApprox(Eigen::Matrix4d(globalStiffness), 1e-12));
}

TEST(FreeStiffnessMatrix, GivenNoDofsFree_WhenCreatingKff_ExpectEmptyMatrix)
{
    auto globalStiffness = makeTestGlobalStiffness();
    std::vector<int> freeDofs;

    auto actual = StructuralSolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

    EXPECT_EQ(actual.rows(), 0);
    EXPECT_EQ(actual.cols(), 0);
}

TEST(FreeStiffnessMatrix, GivenFreeDofsInNonascendingOrder_WhenCreatingKff_ExpectSameOrderInRowsAndColumns)
{
    auto globalStiffness = makeTestGlobalStiffness();
    std::vector<int> freeDofs{3, 0, 2};

    auto actual = StructuralSolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

    Eigen::Matrix3d expected;
    expected << 40.0, 3.0, 5.0,
                 3.0, 10.0, 2.0,
                 5.0, 2.0, 30.0;

    ASSERT_EQ(actual.rows(), 3);
    ASSERT_EQ(actual.cols(), 3);
    EXPECT_TRUE(Eigen::Matrix3d(actual).isApprox(expected, 1e-12));
}

TEST(FreeStiffnessMatrix, GivenOutOfRangeFreeDof_WhenCreatingKff_ExpectOutOfRange)
{
    auto globalStiffness = makeTestGlobalStiffness();

    EXPECT_THROW(StructuralSolverHelpers::create_free_stiffness_matrix(globalStiffness, std::vector<int>{-1}), std::out_of_range);
    EXPECT_THROW(StructuralSolverHelpers::create_free_stiffness_matrix(globalStiffness, std::vector<int>{4}), std::out_of_range);
}

TEST(FreeStiffnessMatrix, GivenDuplicateFreeDof_WhenCreatingKff_ExpectInvalidArgument)
{
    auto globalStiffness = makeTestGlobalStiffness();

    EXPECT_THROW(StructuralSolverHelpers::create_free_stiffness_matrix(globalStiffness, std::vector<int>{1, 1}), std::invalid_argument);
}

TEST(FreeStiffnessMatrix, GivenNonsquareGlobalMatrix_WhenCreatingKff_ExpectInvalidArgument)
{
    Eigen::SparseMatrix<double> nonsquareStiffness(2, 3);

    EXPECT_THROW(StructuralSolverHelpers::create_free_stiffness_matrix(nonsquareStiffness, std::vector<int>{0}), std::invalid_argument);
}

TEST(ReducedForceVector, GivenNonzeroConstrainedDisplacement_WhenCreatingVector_ExpectConstraintCorrection)
{
    Eigen::Matrix3d fullStiffness;
    fullStiffness << 
            4.0, 1.0, 2.0,
            1.0, 3.0, 4.0,
            2.0, 4.0, 5.0;

    Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();

    Eigen::VectorXd globalForce(3);
    globalForce << 10.0, 8.0, 6.0;

    std::vector<int> freeDofs{0, 2};
    std::map<int, double> constrainedDofs{{1, 2.0}};

    Eigen::VectorXd actual = StructuralSolverHelpers::create_reduced_force_vector(globalStiffness, globalForce, freeDofs, constrainedDofs);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_DOUBLE_EQ(actual[0], 8.0);
    EXPECT_DOUBLE_EQ(actual[1], -2.0);
}

TEST(ReducedForceVector, GivenZeroConstrainedDisplacement_WhenCreatingVector_ExpectNoConstraintCorrection)
{
    Eigen::Matrix3d fullStiffness;
    fullStiffness <<
            4.0, 1.0, 2.0,
            1.0, 3.0, 4.0,
            2.0, 4.0, 5.0;

    Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();

    Eigen::VectorXd globalForce(3);
    globalForce << 10.0, 8.0, 6.0;

    std::vector<int> freeDofs{0, 2};
    std::map<int, double> constrainedDofs{{1, 0.0}};

    Eigen::VectorXd actual = StructuralSolverHelpers::create_reduced_force_vector(
        globalStiffness, globalForce, freeDofs, constrainedDofs);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_DOUBLE_EQ(actual[0], 10.0);
    EXPECT_DOUBLE_EQ(actual[1], 6.0);
}

TEST(ReducedForceVector, GivenNoConstrainedDofs_WhenCreatingVector_ExpectOriginalForceVector)
{
    Eigen::Matrix3d fullStiffness;
    fullStiffness <<
            4.0, 1.0, 2.0,
            1.0, 3.0, 4.0,
            2.0, 4.0, 5.0;

    Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();

    Eigen::VectorXd globalForce(3);
    globalForce << 10.0, 8.0, 6.0;

    std::vector<int> freeDofs{0, 1, 2};
    std::map<int, double> constrainedDofs{};

    Eigen::VectorXd actual = StructuralSolverHelpers::create_reduced_force_vector(
        globalStiffness, globalForce, freeDofs, constrainedDofs);

    ASSERT_EQ(actual.size(), 3);
    EXPECT_DOUBLE_EQ(actual[0], 10.0);
    EXPECT_DOUBLE_EQ(actual[1], 8.0);
    EXPECT_DOUBLE_EQ(actual[2], 6.0);
}

TEST(ReducedForceVector, GivenMultipleConstrainedDofs_WhenCreatingVector_ExpectCorrectionsToAccumulate)
{
    Eigen::Matrix3d fullStiffness;
    fullStiffness <<
            4.0, 1.0, 2.0,
            1.0, 3.0, 4.0,
            2.0, 4.0, 5.0;

    Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();

    Eigen::VectorXd globalForce(3);
    globalForce << 10.0, 8.0, 6.0;

    std::vector<int> freeDofs{1};
    std::map<int, double> constrainedDofs{
        {0, 1.0},
        {2, -2.0}
    };

    Eigen::VectorXd actual = StructuralSolverHelpers::create_reduced_force_vector(
        globalStiffness, globalForce, freeDofs, constrainedDofs);

    ASSERT_EQ(actual.size(), 1);
    EXPECT_DOUBLE_EQ(actual[0], 15.0);
}

TEST(ReducedForceVector, GivenFreeDofsInNonascendingOrder_WhenCreatingVector_ExpectSameOrder)
{
    Eigen::Matrix3d fullStiffness;
    fullStiffness <<
            4.0, 1.0, 2.0,
            1.0, 3.0, 4.0,
            2.0, 4.0, 5.0;

    Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();

    Eigen::VectorXd globalForce(3);
    globalForce << 10.0, 8.0, 6.0;

    std::vector<int> freeDofs{2, 0};
    std::map<int, double> constrainedDofs{{1, 2.0}};

    Eigen::VectorXd actual = StructuralSolverHelpers::create_reduced_force_vector(
        globalStiffness, globalForce, freeDofs, constrainedDofs);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_DOUBLE_EQ(actual[0], -2.0);
    EXPECT_DOUBLE_EQ(actual[1], 8.0);
}

TEST(ReducedForceVector, GivenAllDofsConstrained_WhenCreatingVector_ExpectEmptyVector)
{
    Eigen::Matrix3d fullStiffness;
    fullStiffness <<
            4.0, 1.0, 2.0,
            1.0, 3.0, 4.0,
            2.0, 4.0, 5.0;

    Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();

    Eigen::VectorXd globalForce(3);
    globalForce << 10.0, 8.0, 6.0;

    std::vector<int> freeDofs{};
    std::map<int, double> constrainedDofs{
        {0, 0.0},
        {1, 1.0},
        {2, -2.0}
    };

    Eigen::VectorXd actual = StructuralSolverHelpers::create_reduced_force_vector(
        globalStiffness, globalForce, freeDofs, constrainedDofs);

    EXPECT_EQ(actual.size(), 0);
}