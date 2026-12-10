#include "gtest/gtest.h"
#include "materials/IsotropicMaterial.hpp"
#include "Mesher.hpp"

#include <Eigen/Dense>
#include "UnassignedMaterialException.hpp"

TEST(IsotropicMaterial, GivenAModulusOfElasticityAndPoissons_WhenComputingConstitutiveMatrix_ExpectCorrectMatrix)
{
    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1);
    Eigen::Matrix<double, 6, 6> expectedMatrix;
    expectedMatrix <<
        1.2, 0.4, 0.4, 0.0, 0.0, 0.0,
        0.4, 1.2, 0.4, 0.0, 0.0, 0.0,
        0.4, 0.4, 1.2, 0.0, 0.0, 0.0,
        0.0, 0.0, 0.0, 0.4, 0.0, 0.0,
        0.0, 0.0, 0.0, 0.0, 0.4, 0.0,
        0.0, 0.0, 0.0, 0.0, 0.0, 0.4;

    Eigen::Matrix<double, 6, 6> actualMatrix = material.calculate_constitutive_matrix();

    for (int row = 0; row < 6; ++row) 
    {
        for (int col = 0; col < 6; ++col) 
        {
            EXPECT_NEAR(actualMatrix(row, col), expectedMatrix(row, col), 1e-12);
        }
    }
}

TEST(IsotropicMaterial, GivenNoModulusOfElasticityOrPoissonsRatio_WhenComputingConstitutiveMatrix_ExpectUnassignedMaterialException)
{
    IsotropicMaterial material;
    EXPECT_THROW(material.calculate_constitutive_matrix(), UnassignedMaterialException);
    material.set_poissons_ratio(0.3);
    EXPECT_THROW(material.calculate_constitutive_matrix(), UnassignedMaterialException);
    IsotropicMaterial otherMaterial;
    otherMaterial.set_modulus_of_elasticity(25);
    EXPECT_THROW(otherMaterial.calculate_constitutive_matrix(), UnassignedMaterialException);
}

TEST(IsotropicMaterial, GivenAMaterial_WhenComputingConstitutiveMatrix_ExpectSymmetricMatrix)
{
    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    Eigen::Matrix<double, 6, 6> actualMatrix =
        material.calculate_constitutive_matrix();

    for (int row = 0; row < 6; ++row)
    {
        for (int col = 0; col < 6; ++col)
        {
            EXPECT_NEAR(actualMatrix(row, col), actualMatrix(col, row), 1e-12);
        }
    }
}

TEST(IsotropicMaterial, GivenAPureEngineeringShearStrain_WhenComputingStress_ExpectCorrectShearStress)
{
    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    Eigen::Matrix<double, 6, 1> strain =
        Eigen::Matrix<double, 6, 1>::Zero();
    strain(3) = 0.01;

    Eigen::Matrix<double, 6, 1> stress =
        material.calculate_constitutive_matrix() * strain;

    EXPECT_NEAR(stress(0), 0.0, 1e-12);
    EXPECT_NEAR(stress(1), 0.0, 1e-12);
    EXPECT_NEAR(stress(2), 0.0, 1e-12);
    EXPECT_NEAR(stress(3), 0.004, 1e-12);
    EXPECT_NEAR(stress(4), 0.0, 1e-12);
    EXPECT_NEAR(stress(5), 0.0, 1e-12);
}

TEST(IsotropicMaterial, GivenMaterialsWithSamePoissonsRatioAndDoubledModulusOfElasticity_WhenComputingConstitutiveMatrices_ExpectEntriesToDouble)
{
    IsotropicMaterial firstMaterial{};
    firstMaterial.set_poissons_ratio(0.25);
    firstMaterial.set_modulus_of_elasticity(1.0);

    IsotropicMaterial secondMaterial{};
    secondMaterial.set_poissons_ratio(0.25);
    secondMaterial.set_modulus_of_elasticity(2.0);

    Eigen::Matrix<double, 6, 6> firstMatrix =
        firstMaterial.calculate_constitutive_matrix();
    Eigen::Matrix<double, 6, 6> secondMatrix =
        secondMaterial.calculate_constitutive_matrix();

    for (int row = 0; row < 6; ++row)
    {
        for (int col = 0; col < 6; ++col)
        {
            EXPECT_NEAR(secondMatrix(row, col), 2.0 * firstMatrix(row, col), 1e-12);
        }
    }
}

TEST(IsotropicMaterial, GivenAMaterialWithValidProperties_WhenComputingConstitutiveMatrix_ExpectPositiveDefiniteMatrix)
{
    IsotropicMaterial material{};
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(1.0);

    Eigen::Matrix<double, 6, 6> matrix =
        material.calculate_constitutive_matrix();

    Eigen::LLT<Eigen::Matrix<double, 6, 6>> factorization(matrix);

    EXPECT_EQ(factorization.info(), Eigen::Success);
}