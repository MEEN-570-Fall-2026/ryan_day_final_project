#include "gtest/gtest.h"
#include "Mesh.hpp"
#include "Mesher.hpp"
#include "Tetrahedron.hpp"
#include "SolverHelpers.hpp"


namespace {
    Mesh crate_unit_cube_mesh()
    {
        Mesher mesher;
        Cube cube{1, 1, 1};
        return *mesher.create_mesh(cube, 1, 1, 1);
    }

    std::shared_ptr<Mesh> make_unit_cube_mesh()
    {
        Cube cube{1.0, 1.0, 1.0};
        Mesher mesher;
        return mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    }
}


TEST(GlobalDegreesOfFreedom, GivenTetrahedronUsingMeshNodes_WhenComputingGlobal3DegreesOfFreedom_ExpectCorrectGlobalDofs)
{
   Cube cube{1.0, 1.0, 1.0};
   Mesher mesher;
   std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
   std::vector<std::shared_ptr<Point>> nodes = mesh->get_point_cloud();
   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{nodes[0], nodes[1], nodes[2], nodes[4]}};

   const std::array<int, 12> expected{
       0, 1, 2,
       3, 4, 5,
       6, 7, 8,
       12, 13, 14
   };

   EXPECT_EQ(SolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet), expected);
}

TEST(GlobalDegreesOfFreedom,
    GivenTetrahedronVerticesInDifferentOrder_WhenComputingGlobalDofs_ExpectDofsToFollowVertexOrder)
{
   auto mesh = make_unit_cube_mesh();
   const auto& nodes = mesh->get_point_cloud();

   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
       nodes[7], nodes[0], nodes[4], nodes[2]
   }};

   const std::array<int, 12> expected{
       21, 22, 23,  // node 7
       0,  1,  2,   // node 0
       12, 13, 14,  // node 4
       6,  7,  8    // node 2
   };

   EXPECT_EQ(
       SolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet),
       expected
   );
}

TEST(GlobalDegreesOfFreedom,
    GivenTetrahedronUsingLastMeshNode_WhenComputingGlobalDofs_ExpectHighestDofs)
{
   auto mesh = make_unit_cube_mesh();
   const auto& nodes = mesh->get_point_cloud();

   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
       nodes[7], nodes[0], nodes[1], nodes[2]
   }};

   const auto dofs =
       SolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet);

   EXPECT_EQ(dofs[0], 21);  // node 7 x
   EXPECT_EQ(dofs[1], 22);  // node 7 y
   EXPECT_EQ(dofs[2], 23);  // node 7 z, highest global DOF in this mesh
}

TEST(GlobalDegreesOfFreedom,
    GivenTetrahedronWithPointOutsideMesh_WhenComputingGlobalDofs_ExpectOutOfRange)
{
   auto mesh = make_unit_cube_mesh();
   const auto& nodes = mesh->get_point_cloud();
   auto outsidePoint = std::make_shared<Point>(10.0, 10.0, 10.0);

   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
       nodes[0], nodes[1], nodes[2], outsidePoint
   }};

   EXPECT_THROW(
       SolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet),
       std::out_of_range
   );
}