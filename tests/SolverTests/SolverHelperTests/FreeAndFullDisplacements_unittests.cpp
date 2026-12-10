#include "gtest/gtest.h"
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include "SolverHelpers.hpp"
#include "StructuralSolverHelpers.hpp"

TEST(FreeDisplacements, GivenSmallReducedSystem_WhenSolving_ExpectKnownDisplacements)
{
    Eigen::Matrix2d denseFreeStiffnessMatrix;
    denseFreeStiffnessMatrix << 
        4.0, 1.0,
        1.0, 3.0;

    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseFreeStiffnessMatrix.sparseView();

    Eigen::VectorXd reducedForce(2);
    reducedForce << 1.0, 2.0;

    Eigen::VectorXd actual = StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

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

    Eigen::VectorXd actual = StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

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

    Eigen::VectorXd actual = StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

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

    Eigen::VectorXd actual = StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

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

    Eigen::VectorXd actual = StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce);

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

    EXPECT_THROW(StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce), std::invalid_argument);
}

TEST(FreeDisplacements, GivenSingularStiffnessMatrix_WhenSolving_ExpectRuntimeError)
{
    Eigen::Matrix2d denseK;
    denseK << 1.0, 2.0,
              2.0, 4.0;
    Eigen::SparseMatrix<double> freeStiffnessMatrix = denseK.sparseView();

    Eigen::VectorXd reducedForce(2);
    reducedForce << 1.0, 2.0;

    EXPECT_THROW(StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForce), std::runtime_error);
}

TEST(FullDisplacementVector, GivenFreeAndConstrainedDisplacements_WhenCreatingVector_ExpectValuesAtGlobalDofs)
{
    Eigen::SparseMatrix<double> globalStiffness(6, 6);

    std::vector<int> freeDofs{1, 3, 4};

    Eigen::VectorXd freeDisplacements(3);
    freeDisplacements << 1.1, -2.2, 0.3;

    std::map<int, double> prescribedDofs{
        {0, 0.1},
        {2, -0.2},
        {5, 0.0}
    };

    Eigen::VectorXd actual = StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs);

    Eigen::VectorXd expected(6);
    expected << 0.1, 1.1, -0.2, -2.2, 0.3, 0.0;

    ASSERT_EQ(actual.size(), expected.size());
    for (Eigen::Index i = 0; i < expected.size(); ++i) {
        EXPECT_DOUBLE_EQ(actual[i], expected[i]);
    }
}

TEST(FullDisplacementVector, GivenAllDofsFree_WhenCreatingVector_ExpectFreeValuesAtGlobalDofs)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{0, 1, 2, 3};

    Eigen::VectorXd freeDisplacements(4);
    freeDisplacements << -1.0, 0.0, 2.5, 4.0;

    std::map<int, double> prescribedDofs;

    Eigen::VectorXd actual = StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs);

    ASSERT_EQ(actual.size(), 4);
    EXPECT_DOUBLE_EQ(actual[0], -1.0);
    EXPECT_DOUBLE_EQ(actual[1], 0.0);
    EXPECT_DOUBLE_EQ(actual[2], 2.5);
    EXPECT_DOUBLE_EQ(actual[3], 4.0);
}

TEST(FullDisplacementVector, GivenAllDofsConstrained_WhenCreatingVector_ExpectPrescribedValues)
{
    Eigen::SparseMatrix<double> globalStiffness(3, 3);

    std::vector<int> freeDofs;
    Eigen::VectorXd freeDisplacements(0);

    std::map<int, double> prescribedDofs{
        {0, 1.0},
        {1, -2.0},
        {2, 0.0}
    };

    Eigen::VectorXd actual = StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs);

    ASSERT_EQ(actual.size(), 3);
    EXPECT_DOUBLE_EQ(actual[0], 1.0);
    EXPECT_DOUBLE_EQ(actual[1], -2.0);
    EXPECT_DOUBLE_EQ(actual[2], 0.0);
}

TEST(FullDisplacementVector, GivenFreeDofsInNonascendingOrder_WhenCreatingVector_ExpectValuesAtCorrectIndices)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{3, 0};

    Eigen::VectorXd freeDisplacements(2);
    freeDisplacements << 7.0, -2.0;

    std::map<int, double> prescribedDofs{
        {1, 0.5},
        {2, 0.0}
    };

    Eigen::VectorXd actual = StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs);

    Eigen::VectorXd expected(4);
    expected << -2.0, 0.5, 0.0, 7.0;

    ASSERT_EQ(actual.size(), expected.size());
    for (Eigen::Index i = 0; i < expected.size(); ++i) {
        EXPECT_DOUBLE_EQ(actual[i], expected[i]);
    }
}

TEST(FullDisplacementVector, GivenZeroDofs_WhenCreatingVector_ExpectEmptyVector)
{
    Eigen::SparseMatrix<double> globalStiffness(0, 0);

    std::vector<int> freeDofs;
    Eigen::VectorXd freeDisplacements(0);
    std::map<int, double> prescribedDofs;

    Eigen::VectorXd actual = StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs);

    EXPECT_EQ(actual.size(), 0);
}

TEST(FullDisplacementVector, GivenMismatchedFreeDofAndValueCounts_WhenCreatingVector_ExpectInvalidArgument)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{0, 1};
    Eigen::VectorXd freeDisplacements(1);
    freeDisplacements << 1.0;

    std::map<int, double> prescribedDofs{
        {2, 0.0},
        {3, 0.0}
    };

    EXPECT_THROW(StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs), std::invalid_argument);
}

TEST(FullDisplacementVector, GivenOutOfRangeFreeDof_WhenCreatingVector_ExpectOutOfRange)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{-1, 1, 2};
    Eigen::VectorXd freeDisplacements(3);
    freeDisplacements << 1.0, 2.0, 3.0;

    std::map<int, double> prescribedDofs{{3, 0.0}};

    EXPECT_THROW(StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs), std::out_of_range);
}

TEST(FullDisplacementVector, GivenOutOfRangePrescribedDof_WhenCreatingVector_ExpectOutOfRange)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{0, 1, 2};
    Eigen::VectorXd freeDisplacements(3);
    freeDisplacements << 1.0, 2.0, 3.0;

    std::map<int, double> prescribedDofs{{4, 0.0}};

    EXPECT_THROW(StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs), std::out_of_range);
}

TEST(FullDisplacementVector, GivenDofListedAsBothFreeAndPrescribed_WhenCreatingVector_ExpectInvalidArgument)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{0, 1, 2};
    Eigen::VectorXd freeDisplacements(3);
    freeDisplacements << 1.0, 2.0, 3.0;

    std::map<int, double> prescribedDofs{
        {2, 0.5},
        {3, 0.0}
    };

    EXPECT_THROW(StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs), std::invalid_argument);
}

TEST(FullDisplacementVector, GivenDuplicateFreeDof_WhenCreatingVector_ExpectInvalidArgument)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{0, 0, 2};
    Eigen::VectorXd freeDisplacements(3);
    freeDisplacements << 1.0, 2.0, 3.0;

    std::map<int, double> prescribedDofs{{1, 0.0}};

    EXPECT_THROW(StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs), std::invalid_argument);
}

TEST(FullDisplacementVector, GivenDofMissingFromFreeAndPrescribedSets_WhenCreatingVector_ExpectInvalidArgument)
{
    Eigen::SparseMatrix<double> globalStiffness(4, 4);

    std::vector<int> freeDofs{0, 1};
    Eigen::VectorXd freeDisplacements(2);
    freeDisplacements << 1.0, 2.0;

    std::map<int, double> prescribedDofs{{2, 0.0}};

    EXPECT_THROW(StructuralSolverHelpers::create_full_displacement_vector(globalStiffness, freeDofs, freeDisplacements, prescribedDofs), std::invalid_argument);
}