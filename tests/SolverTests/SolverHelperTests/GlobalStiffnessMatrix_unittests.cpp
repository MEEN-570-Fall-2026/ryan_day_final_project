#include "gtest/gtest.h"
#include "Mesh.hpp"
#include "Mesher.hpp"
#include "Tetrahedron.hpp"
#include "SolverHelpers.hpp"
#include <Eigen/Dense>


TEST(GlobalStiffnessMatrix, GivenOneTetrahedron_WhenAssembling_ExpectElementEntriesAtMappedGlobalDofs)
{
   Cube cube{1.0, 1.0, 1.0};
   Mesher mesher;
   std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);

   const auto& nodes = mesh->get_point_cloud();
   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
       nodes[0], nodes[1], nodes[2], nodes[4]
   }};

   Eigen::Matrix<double, 12, 12> elementStiffness;
   elementStiffness.setZero();

   elementStiffness(0, 0) = 10.0;
   elementStiffness(0, 1) = 2.0;
   elementStiffness(1, 0) = 2.0;
   elementStiffness(0, 11) = 3.0;
   elementStiffness(11, 0) = 3.0;
   elementStiffness(11, 11) = 7.0;

   const auto globalStiffness =
       SolverHelpers::assemble_global_stiffness_matrix(
           *mesh,
           std::vector<Tetrahedron>{tet},
           std::vector<Eigen::Matrix<double, 12, 12>>{elementStiffness}
       );

   // The mesh has 8 nodes, with 3 DOFs per node.
   ASSERT_EQ(globalStiffness.rows(), 24);
   ASSERT_EQ(globalStiffness.cols(), 24);

   // Local DOFs map to global DOFs:
   // local 0 -> global 0; local 1 -> global 1; local 11 -> global 14.
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(0, 0), 10.0);
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(0, 1), 2.0);
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(1, 0), 2.0);
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(0, 14), 3.0);
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(14, 0), 3.0);
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(14, 14), 7.0);

   // Node 3 is not part of this tetrahedron, so its x-x entry stays zero.
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(9, 9), 0.0);
}
