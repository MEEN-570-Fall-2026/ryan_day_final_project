#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"
#include "StructuralSolverHelpers.hpp"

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
    Eigen::Matrix<double, 6, 12> actualMatrix = StructuralSolverHelpers::compute_strain_displacement_matrix(tet);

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

TEST(StrainDisplacementMatrix, GivenAUnitTetrahedronAndAUniformTranslation_WhenComputingStrain_ExpectZeroStrain)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{0, 1, 0}),
        std::make_shared<Point>(Point{0, 0, 1})
    };
    Tetrahedron tet{vertices};

    Eigen::Matrix<double, 6, 12> B = StructuralSolverHelpers::compute_strain_displacement_matrix(tet);

    Eigen::Matrix<double, 12, 1> displacements;
    for (int node = 0; node < 4; ++node) {
        displacements.segment<3>(3 * node) = Eigen::Vector3d{2.0, -1.0, 4.0};
    }

    Eigen::Matrix<double, 6, 1> strain = B * displacements;

    for (int i = 0; i < 6; ++i) {
        EXPECT_NEAR(strain(i), 0.0, 1e-12);
    }
}

TEST(StrainDisplacementMatrix, GivenAUnitTetrahedronAndARigidRotation_WhenComputingStrain_ExpectZeroStrain)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{0, 1, 0}),
        std::make_shared<Point>(Point{0, 0, 1})
    };
    Tetrahedron tet{vertices};

    Eigen::Matrix<double, 6, 12> B = StructuralSolverHelpers::compute_strain_displacement_matrix(tet);

    Eigen::Matrix3d rotationGradient;
    rotationGradient <<
         0.0, -0.4, -0.3,
         0.4,  0.0, -0.2,
         0.3,  0.2,  0.0;

    const Eigen::Vector3d coordinates[4] = {
        Eigen::Vector3d{0, 0, 0},
        Eigen::Vector3d{1, 0, 0},
        Eigen::Vector3d{0, 1, 0},
        Eigen::Vector3d{0, 0, 1}
    };

    Eigen::Matrix<double, 12, 1> displacements;
    for (int node = 0; node < 4; ++node) {
        displacements.segment<3>(3 * node) =
            rotationGradient * coordinates[node];
    }

    Eigen::Matrix<double, 6, 1> strain = B * displacements;

    for (int i = 0; i < 6; ++i) {
        EXPECT_NEAR(strain(i), 0.0, 1e-12);
    }
}

TEST(StrainDisplacementMatrix, GivenASkewedTetrahedronAndAnAffineDisplacementField_WhenComputingStrain_ExpectConstantStrain)
{
    const Eigen::Vector3d coordinates[4] = {
        Eigen::Vector3d{1, 2, -1},
        Eigen::Vector3d{3, 2,  0},
        Eigen::Vector3d{1, 5,  1},
        Eigen::Vector3d{2, 3,  3}
    };

    std::vector<std::shared_ptr<Point>> vertices;
    for (const Eigen::Vector3d& point : coordinates) {
        vertices.push_back(std::make_shared<Point>(
            Point{point(0), point(1), point(2)}));
    }
    Tetrahedron tet{vertices};

    Eigen::Matrix<double, 6, 12> B = StructuralSolverHelpers::compute_strain_displacement_matrix(tet);

    Eigen::Matrix3d displacementGradient;
    displacementGradient <<
         0.10,  0.20, -0.10,
         0.30, -0.05,  0.40,
        -0.20,  0.15,  0.08;

    const Eigen::Vector3d translation{1.0, -2.0, 0.5};

    Eigen::Matrix<double, 12, 1> displacements;
    for (int node = 0; node < 4; ++node) {
        displacements.segment<3>(3 * node) =
            displacementGradient * coordinates[node] + translation;
    }

    Eigen::Matrix<double, 6, 1> strain = B * displacements;

    Eigen::Matrix<double, 6, 1> expectedStrain;
    expectedStrain << 0.10, -0.05, 0.08, 0.50, 0.55, -0.30;

    for (int i = 0; i < 6; ++i) {
        EXPECT_NEAR(strain(i), expectedStrain(i), 1e-12)
            << "strain component " << i;
    }
}