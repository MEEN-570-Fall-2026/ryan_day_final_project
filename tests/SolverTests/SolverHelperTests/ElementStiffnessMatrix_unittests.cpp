#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "StructuralSolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"
#include "materials/IsotropicMaterial.hpp"

#include <Eigen/Dense>
#include <memory>
#include <vector>

namespace {
std::vector<std::shared_ptr<Point>> make_stiffness_test_vertices(double scale = 1.0)
{
    return {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{scale, 0, 0}),
        std::make_shared<Point>(Point{0, scale, 0}),
        std::make_shared<Point>(Point{0, 0, scale})
    };
}
}

TEST(ElementStiffnessMatrix, GivenAUnitTetrahedronAndAnIsotropicMaterial_WhenComputingStiffnessMatrix_ExpectCorrectMatrix)
{
    std::vector<std::shared_ptr<Point>> vertices = {
        std::make_shared<Point>(Point{0, 0, 0}),
        std::make_shared<Point>(Point{1, 0, 0}),
        std::make_shared<Point>(Point{0, 1, 0}),
        std::make_shared<Point>(Point{0, 0, 1})
    };
    Tetrahedron tet{vertices};
    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    Eigen::Matrix<double, 6, 12> B;
    B <<
        -1,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,
         0, -1,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,
         0,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  1,
        -1, -1,  0,  0,  1,  0,  1,  0,  0,  0,  0,  0,
         0, -1, -1,  0,  0,  0,  0,  0,  1,  0,  1,  0,
        -1,  0, -1,  0,  0,  1,  0,  0,  0,  1,  0,  0;

    Eigen::Matrix<double, 6, 6> D;
    D <<
        1.2, 0.4, 0.4, 0.0, 0.0, 0.0,
        0.4, 1.2, 0.4, 0.0, 0.0, 0.0,
        0.4, 0.4, 1.2, 0.0, 0.0, 0.0,
        0.0, 0.0, 0.0, 0.4, 0.0, 0.0,
        0.0, 0.0, 0.0, 0.0, 0.4, 0.0,
        0.0, 0.0, 0.0, 0.0, 0.0, 0.4;

    double volume = 1.0 / 6.0;
    Eigen::Matrix<double, 12, 12> expectedMatrix = volume * B.transpose() * D * B;

    Eigen::Matrix<double, 12, 12> actualMatrix = StructuralSolverHelpers::compute_element_stiffness_matrix(tet, material);

    for (int row = 0; row < 12; ++row)
    {
        for (int col = 0; col < 12; ++col)
        {
            EXPECT_NEAR(actualMatrix(row, col), expectedMatrix(row, col), 1e-12);
        }
    }
}

TEST(ElementStiffnessMatrix, GivenAUnitTetrahedronAndAMaterial_WhenComputingStiffnessMatrix_ExpectSymmetricMatrix)
{
    Tetrahedron tet{make_stiffness_test_vertices()};

    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    const Eigen::Matrix<double, 12, 12> stiffness =
        StructuralSolverHelpers::compute_element_stiffness_matrix(tet, material);

    for (int row = 0; row < 12; ++row) {
        for (int col = 0; col < 12; ++col) {
            EXPECT_NEAR(stiffness(row, col), stiffness(col, row), 1e-12)
                << "row " << row << ", column " << col;
        }
    }
}

TEST(ElementStiffnessMatrix, GivenMaterialsWithSamePoissonsRatioAndDoubledModulusOfElasticity_WhenComputingStiffnessMatrices_ExpectEntriesToDouble)
{
    Tetrahedron tet{make_stiffness_test_vertices()};

    IsotropicMaterial firstMaterial{};
    firstMaterial.set_poissons_ratio(0.25);
    firstMaterial.set_modulus_of_elasticity(1.0);

    IsotropicMaterial secondMaterial{};
    secondMaterial.set_poissons_ratio(0.25);
    secondMaterial.set_modulus_of_elasticity(2.0);

    const auto firstMatrix =
        StructuralSolverHelpers::compute_element_stiffness_matrix(tet, firstMaterial);
    const auto secondMatrix =
        StructuralSolverHelpers::compute_element_stiffness_matrix(tet, secondMaterial);

    for (int row = 0; row < 12; ++row) {
        for (int col = 0; col < 12; ++col) {
            EXPECT_NEAR(secondMatrix(row, col), 2.0 * firstMatrix(row, col), 1e-12)
                << "row " << row << ", column " << col;
        }
    }
}

TEST(ElementStiffnessMatrix, GivenATetrahedronAndAUniformTranslation_WhenApplyingStiffnessMatrix_ExpectZeroNodalForces)
{
    Tetrahedron tet{make_stiffness_test_vertices()};

    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    const Eigen::Matrix<double, 12, 12> stiffness =
        StructuralSolverHelpers::compute_element_stiffness_matrix(tet, material);

    Eigen::Matrix<double, 12, 1> displacements;
    for (int node = 0; node < 4; ++node) {
        displacements.segment<3>(3 * node) = Eigen::Vector3d{2.0, -1.0, 4.0};
    }

    const Eigen::Matrix<double, 12, 1> nodalForces = stiffness * displacements;

    for (int i = 0; i < 12; ++i) {
        EXPECT_NEAR(nodalForces(i), 0.0, 1e-12);
    }
}

TEST(ElementStiffnessMatrix, GivenAUniformlyScaledTetrahedronAndAMaterial_WhenComputingStiffnessMatrix_ExpectStiffnessToScaleLinearly)
{
    Tetrahedron unitTet{make_stiffness_test_vertices(1.0)};
    Tetrahedron scaledTet{make_stiffness_test_vertices(2.0)};

    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    const auto unitMatrix =
        StructuralSolverHelpers::compute_element_stiffness_matrix(unitTet, material);
    const auto scaledMatrix =
        StructuralSolverHelpers::compute_element_stiffness_matrix(scaledTet, material);

    for (int row = 0; row < 12; ++row) {
        for (int col = 0; col < 12; ++col) {
            EXPECT_NEAR(scaledMatrix(row, col), 2.0 * unitMatrix(row, col), 1e-12)
                << "row " << row << ", column " << col;
        }
    }
}

TEST(ElementStiffnessMatrix, GivenAUnitTetrahedronAndANodalDisplacement_WhenComputingStrainEnergy_ExpectNonnegativeEnergy)
{
    Tetrahedron tet{make_stiffness_test_vertices()};

    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    const Eigen::Matrix<double, 12, 12> stiffness =
        StructuralSolverHelpers::compute_element_stiffness_matrix(tet, material);

    Eigen::Matrix<double, 12, 1> displacements;
    for (int i = 0; i < 12; ++i) {
        displacements(i) = static_cast<double>(i + 1) / 10.0;
    }

    const double strainEnergy = displacements.dot(stiffness * displacements);

    EXPECT_GE(strainEnergy, -1e-12);
}