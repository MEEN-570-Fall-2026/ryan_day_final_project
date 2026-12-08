#include "gtest/gtest.h"
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include "SolverHelpers.hpp"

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
}

TEST(FreeStiffnessMatrix, GivenFreeDofList_WhenCreatingKff_ExpectFreeRowsAndColumns)
{
    Eigen::Matrix4d fullStiffness;
    fullStiffness << 10.0, 1.0, 2.0, 3.0,
               1.0, 20.0, 4.0, 0.0,
               2.0, 4.0, 30.0, 5.0,
               3.0, 0.0, 5.0, 40.0;

    const Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();
    const std::vector<int> freeDofs{0, 2, 3};

    const Eigen::SparseMatrix<double> actual = SolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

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
    const auto globalStiffness = makeTestGlobalStiffness();
    const std::vector<int> freeDofs{0, 1, 2, 3};

    const auto actual = SolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

    ASSERT_EQ(actual.rows(), 4);
    ASSERT_EQ(actual.cols(), 4);
    EXPECT_TRUE(Eigen::Matrix4d(actual).isApprox(Eigen::Matrix4d(globalStiffness), 1e-12));
}

TEST(FreeStiffnessMatrix, GivenNoDofsFree_WhenCreatingKff_ExpectEmptyMatrix)
{
    const auto globalStiffness = makeTestGlobalStiffness();
    const std::vector<int> freeDofs;

    const auto actual = SolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

    EXPECT_EQ(actual.rows(), 0);
    EXPECT_EQ(actual.cols(), 0);
}

TEST(FreeStiffnessMatrix, GivenFreeDofsInNonascendingOrder_WhenCreatingKff_ExpectSameOrderInRowsAndColumns)
{
    const auto globalStiffness = makeTestGlobalStiffness();
    const std::vector<int> freeDofs{3, 0, 2};

    const auto actual = SolverHelpers::create_free_stiffness_matrix(globalStiffness, freeDofs);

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
    const auto globalStiffness = makeTestGlobalStiffness();

    EXPECT_THROW(SolverHelpers::create_free_stiffness_matrix(globalStiffness, std::vector<int>{-1}), std::out_of_range);
    EXPECT_THROW(SolverHelpers::create_free_stiffness_matrix(globalStiffness, std::vector<int>{4}), std::out_of_range);
}

TEST(FreeStiffnessMatrix, GivenDuplicateFreeDof_WhenCreatingKff_ExpectInvalidArgument)
{
    const auto globalStiffness = makeTestGlobalStiffness();

    EXPECT_THROW(SolverHelpers::create_free_stiffness_matrix(globalStiffness, std::vector<int>{1, 1}), std::invalid_argument);
}

TEST(FreeStiffnessMatrix, GivenNonsquareGlobalMatrix_WhenCreatingKff_ExpectInvalidArgument)
{
    Eigen::SparseMatrix<double> nonsquareStiffness(2, 3);

    EXPECT_THROW(SolverHelpers::create_free_stiffness_matrix(nonsquareStiffness, std::vector<int>{0}), std::invalid_argument);
}

TEST(ReducedForceVector, GivenNonzeroConstrainedDisplacement_WhenCreatingVector_ExpectConstraintCorrection)
{
    Eigen::Matrix3d fullStiffness;
    fullStiffness << 
            4.0, 1.0, 2.0,
            1.0, 3.0, 4.0,
            2.0, 4.0, 5.0;

    const Eigen::SparseMatrix<double> globalStiffness = fullStiffness.sparseView();

    Eigen::VectorXd globalForce(3);
    globalForce << 10.0, 8.0, 6.0;

    const std::vector<int> freeDofs{0, 2};
    const std::map<int, double> constrainedDofs{{1, 2.0}};

    const Eigen::VectorXd actual = SolverHelpers::create_reduced_force_vector(globalStiffness, globalForce, freeDofs, constrainedDofs);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_DOUBLE_EQ(actual[0], 8.0);
    EXPECT_DOUBLE_EQ(actual[1], -2.0);
}