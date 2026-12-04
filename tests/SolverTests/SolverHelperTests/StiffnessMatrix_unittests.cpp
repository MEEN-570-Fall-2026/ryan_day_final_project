#include "gtest/gtest.h"
#include "SolverHelpers.hpp"
#include "Point.hpp"
#include "Tetrahedron.hpp"
#include "materials/IsotropicMaterial.hpp"

#include <Eigen/Dense>
#include <memory>
#include <vector>

TEST(StiffnessMatrix, GivenAUnitTetrahedronAndAnIsotropicMaterial_WhenComputingStiffnessMatrix_ExpectCorrectMatrix)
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

    Eigen::Matrix<double, 12, 12> actualMatrix = SolverHelpers::compute_element_stiffness_matrix(tet, material);

    for (int row = 0; row < 12; ++row)
    {
        for (int col = 0; col < 12; ++col)
        {
            EXPECT_NEAR(actualMatrix(row, col), expectedMatrix(row, col), 1e-12);
        }
    }
}