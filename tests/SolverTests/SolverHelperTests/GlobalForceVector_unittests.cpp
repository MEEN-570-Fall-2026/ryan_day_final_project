#include "gtest/gtest.h"
#include "Mesher.hpp"
#include "Mesh.hpp"
#include "primitives3d/Cube.hpp"
#include "loads/PointLoad.hpp"
#include "SolverHelpers.hpp"
#include <memory>

namespace
{
    std::shared_ptr<Mesh> make_unit_mesh()
    {
        Cube cube{1.0, 1.0, 1.0};
        Mesher mesher;
        return mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    }
}

TEST(GlobalForceVector, GivenAUnitMeshAndAPointLoadOnNode_WhenCreatingGlobalForceVectorToFirstPoint_ExpectLoadInFirstPortionOfMatrix)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> points = mesh->get_point_cloud();
    std::vector<PointLoad> loads;
    loads.push_back(PointLoad{*points[0], 1, 1, 1});

    Eigen::VectorXd expectedForceVector = Eigen::VectorXd::Zero(24);
    expectedForceVector[0] = 1;
    expectedForceVector[1] = 1;
    expectedForceVector[2] = 1;


    Eigen::VectorXd actualForceVector = SolverHelpers::get_global_force_vector(loads, *mesh);
    
    ASSERT_EQ(actualForceVector.size(), expectedForceVector.size());
    for (int i = 0; i < expectedForceVector.size(); i++)
    {
        EXPECT_NEAR(actualForceVector[i], expectedForceVector[i], 1e-12);
    }
}

TEST(GlobalForceVector, GivenPointLoadOnLastMeshNode_WhenCreatingVector_ExpectLoadAtLastNodeDofs)
{
   auto mesh = make_unit_mesh();
   const auto& points = mesh->get_point_cloud();

   std::vector<PointLoad> loads{
       PointLoad{*points[7], 2.0, -3.0, 4.0}
   };

   const Eigen::VectorXd actual =
       SolverHelpers::get_global_force_vector(loads, *mesh);

   ASSERT_EQ(actual.size(), 24);
   EXPECT_NEAR(actual[21],  2.0, 1e-12);
   EXPECT_NEAR(actual[22], -3.0, 1e-12);
   EXPECT_NEAR(actual[23],  4.0, 1e-12);

   for (Eigen::Index i = 0; i < 21; ++i) {
       EXPECT_NEAR(actual[i], 0.0, 1e-12);
   }
}

TEST(GlobalForceVector, GivenMultipleLoadsOnSameNode_WhenCreatingVector_ExpectLoadsToAccumulate)
{
   auto mesh = make_unit_mesh();
   const auto& points = mesh->get_point_cloud();

   std::vector<PointLoad> loads{
       PointLoad{*points[0], 1.0, 2.0, 3.0},
       PointLoad{*points[0], 4.0, 5.0, 6.0}
   };

   const Eigen::VectorXd actual =
       SolverHelpers::get_global_force_vector(loads, *mesh);

   ASSERT_EQ(actual.size(), 24);
   EXPECT_NEAR(actual[0], 5.0, 1e-12);
   EXPECT_NEAR(actual[1], 7.0, 1e-12);
   EXPECT_NEAR(actual[2], 9.0, 1e-12);

   for (Eigen::Index i = 3; i < actual.size(); ++i) {
       EXPECT_NEAR(actual[i], 0.0, 1e-12);
   }
}

TEST(GlobalForceVector, GivenInteriorPointLoad_WhenCreatingVector_ExpectResultantForceToBePreserved)
{
   auto mesh = make_unit_mesh();

   const Eigen::Vector3d appliedForce{8.0, -4.0, 12.0};
   std::vector<PointLoad> loads{
       PointLoad{Point{-0.25, -0.25, -0.25},
                 appliedForce[0], appliedForce[1], appliedForce[2]}
   };

   const Eigen::VectorXd actual =
       SolverHelpers::get_global_force_vector(loads, *mesh);

   ASSERT_EQ(actual.size(), 24);

   Eigen::Vector3d resultant = Eigen::Vector3d::Zero();
   for (Eigen::Index i = 0; i < actual.size(); i += 3) {
       resultant[0] += actual[i];
       resultant[1] += actual[i + 1];
       resultant[2] += actual[i + 2];
   }

   EXPECT_NEAR(resultant[0], appliedForce[0], 1e-12);
   EXPECT_NEAR(resultant[1], appliedForce[1], 1e-12);
   EXPECT_NEAR(resultant[2], appliedForce[2], 1e-12);
}

TEST(GlobalForceVector, GivenNoLoads_WhenCreatingVector_ExpectZeroVectorWithThreeDofsPerNode)
{
   auto mesh = make_unit_mesh();
   std::vector<PointLoad> loads;

   const Eigen::VectorXd actual =
       SolverHelpers::get_global_force_vector(loads, *mesh);

   ASSERT_EQ(actual.size(), 24);
   EXPECT_NEAR(actual.norm(), 0.0, 1e-12);
}