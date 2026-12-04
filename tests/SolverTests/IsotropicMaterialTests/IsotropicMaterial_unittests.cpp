#include "gtest/gtest.h"
#include "materials/IsotropicMaterial.hpp"
#include "mesher.hpp"

#include <Eigen/Dense>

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