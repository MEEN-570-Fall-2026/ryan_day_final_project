#include "gtest/gtest.h"
#include <Eigen/Dense>
#include "Tetrahedron.hpp"
#include "SolverHelpers.hpp"

TEST(ElementStrain,
     GivenLinearExtensionInX_WhenComputingStrain_ExpectKnownXStrain)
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