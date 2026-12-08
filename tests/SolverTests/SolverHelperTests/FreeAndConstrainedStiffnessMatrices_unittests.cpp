#include "gtest/gtest.h"
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include "SolverHelpers.hpp"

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