#include "gtest/gtest.h"
#include <Eigen/Dense>
#include "Tetrahedron.hpp"
#include "SolverHelpers.hpp"

TEST(ElementStrain, GivenLinearExtensionInX_WhenComputingStrain_ExpectKnownXStrain)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        0.0, 0.0, 0.0, 
        0.01, 0.0, 0.0,
        0.0, 0.0, 0.0,  
        0.0, 0.0, 0.0; 

    Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_strain(tet, elementDisplacements);

    Eigen::Matrix<double, 6, 1> expected;
    expected << 0.01, 0.0, 0.0, 0.0, 0.0, 0.0;

    ASSERT_EQ(actual.size(), expected.size());
    for (Eigen::Index i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(actual[i], expected[i], 1e-12);
    }
}

TEST(ElementStrain, GivenRigidTranslation_WhenComputingStrain_ExpectZeroStrain)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        2.0, -1.0, 0.5,
        2.0, -1.0, 0.5,
        2.0, -1.0, 0.5,
        2.0, -1.0, 0.5;

    const Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_strain(tet, elementDisplacements);

    EXPECT_NEAR(actual.norm(), 0.0, 1e-12);
}

TEST(ElementStrain, GivenRigidRotationAboutZ_WhenComputingStrain_ExpectZeroStrain)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};

    const double omega = 0.1;

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
         0.0, 0.0, 0.0,
         0.0, omega, 0.0,
        -omega, 0.0, 0.0,
         0.0, 0.0, 0.0;

    const Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_strain(tet, elementDisplacements);

    EXPECT_NEAR(actual.norm(), 0.0, 1e-12);
}

TEST(ElementStrain, GivenGeneralLinearDisplacementField_WhenComputingStrain_ExpectAllComponents)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        0.00, 0.00, 0.00, 
        0.01, 0.04, 0.07, 
        0.02, 0.05, 0.08, 
        0.03, 0.06, 0.09; 

    const Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_strain(tet, elementDisplacements);

    Eigen::Matrix<double, 6, 1> expected;
    expected << 0.01, 0.05, 0.09, 0.06, 0.14, 0.10;

    for (Eigen::Index i = 0; i < expected.size(); ++i) 
    {
        EXPECT_NEAR(actual[i], expected[i], 1e-12);
    }
}

TEST(ElementStrain, GivenScaledTetrahedronWithLinearXExtension_WhenComputingStrain_ExpectCorrectStrain)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(2.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 3.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 4.0)
    };

    Tetrahedron tet{vertices};

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        0.0, 0.0, 0.0,
        0.02, 0.0, 0.0,
        0.0, 0.0, 0.0,
        0.0, 0.0, 0.0;

    const Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_strain(tet, elementDisplacements);

    Eigen::Matrix<double, 6, 1> expected;
    expected << 0.01, 0.0, 0.0, 0.0, 0.0, 0.0;

    for (Eigen::Index i = 0; i < expected.size(); ++i) 
    {
        EXPECT_NEAR(actual[i], expected[i], 1e-12);
    }
}

TEST(ElementStress, GivenPureXStrainInIsotropicMaterial_WhenComputingStress_ExpectKnownStress)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};
    IsotropicMaterial material;
    material.set_modulus_of_elasticity(200);
    material.set_poissons_ratio(0.25);

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        0.0,   0.0, 0.0, 
        0.001, 0.0, 0.0, 
        0.0,   0.0, 0.0, 
        0.0,   0.0, 0.0; 

    Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_stress(tet, elementDisplacements, material);

    Eigen::Matrix<double, 6, 1> expected;
    expected << 0.24, 0.08, 0.08, 0.0, 0.0, 0.0;

    for (Eigen::Index i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(actual[i], expected[i], 1e-12);
    }
}

TEST(ElementStress, GivenUniaxialStressState_WhenComputingStress_ExpectLateralStressToBeZero)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};
    IsotropicMaterial material;
    material.set_modulus_of_elasticity(200);
    material.set_poissons_ratio(0.25);

    // epsilon_xx = 0.001; lateral strains are -nu * epsilon_xx.
    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        0.0,       0.0,       0.0,
        0.001,     0.0,       0.0,
        0.0,      -0.00025,   0.0,
        0.0,       0.0,      -0.00025;

    Eigen::Matrix<double, 6, 1> actual =
        SolverHelpers::compute_element_stress(tet, elementDisplacements, material);

    Eigen::Matrix<double, 6, 1> expected;
    expected << 0.2, 0.0, 0.0, 0.0, 0.0, 0.0;

    for (Eigen::Index i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(actual[i], expected[i], 1e-12);
    }
}

TEST(ElementStress, GivenPureXYShear_WhenComputingStress_ExpectXYShearStress)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};
    IsotropicMaterial material;
    material.set_modulus_of_elasticity(200);
    material.set_poissons_ratio(0.25);

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        0.0,   0.0, 0.0,
        0.0,   0.0, 0.0,
        0.002, 0.0, 0.0,
        0.0,   0.0, 0.0;

    Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_stress(tet, elementDisplacements, material);

    Eigen::Matrix<double, 6, 1> expected;
    expected << 0.0, 0.0, 0.0, 0.16, 0.0, 0.0;

    for (Eigen::Index i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(actual[i], expected[i], 1e-12);
    }
}

TEST(ElementStress, GivenRigidTranslation_WhenComputingStress_ExpectZeroStress)
{
    std::vector<std::shared_ptr<Point>> vertices{
        std::make_shared<Point>(0.0, 0.0, 0.0),
        std::make_shared<Point>(1.0, 0.0, 0.0),
        std::make_shared<Point>(0.0, 1.0, 0.0),
        std::make_shared<Point>(0.0, 0.0, 1.0)
    };

    Tetrahedron tet{vertices};
    IsotropicMaterial material;
    material.set_modulus_of_elasticity(200);
    material.set_poissons_ratio(0.25);

    Eigen::Matrix<double, 12, 1> elementDisplacements;
    elementDisplacements <<
        2.0, -1.0, 0.5,
        2.0, -1.0, 0.5,
        2.0, -1.0, 0.5,
        2.0, -1.0, 0.5;

    Eigen::Matrix<double, 6, 1> actual = SolverHelpers::compute_element_stress(tet, elementDisplacements, material);

    EXPECT_NEAR(actual.norm(), 0.0, 1e-12);
}

TEST(ReactionForceVector, GivenOneConstrainedDof_WhenComputingReactions_ExpectSupportReaction)
{
    Eigen::Matrix2d denseStiffness;
    denseStiffness << 4.0, -2.0,
                     -2.0,  2.0;

    Eigen::SparseMatrix<double> globalStiffness = denseStiffness.sparseView();

    Eigen::VectorXd displacements(2);
    displacements << 0.0, 3.0;

    Eigen::VectorXd globalForce(2);
    globalForce << 0.0, 6.0;

    std::map<int, double> constrainedDofs{{0, 0.0}};

    Eigen::VectorXd actual = SolverHelpers::create_reaction_force_vector(globalStiffness, displacements, globalForce, constrainedDofs);

    ASSERT_EQ(actual.size(), 2);
    EXPECT_DOUBLE_EQ(actual[0], -6.0); 
    EXPECT_DOUBLE_EQ(actual[1], 0.0); 
}