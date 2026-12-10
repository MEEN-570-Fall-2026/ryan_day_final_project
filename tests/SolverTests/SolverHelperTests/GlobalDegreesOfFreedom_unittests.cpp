#include "gtest/gtest.h"
#include "Mesh.hpp"
#include "Mesher.hpp"
#include "Tetrahedron.hpp"
#include "SolverHelpers.hpp"
#include "StructuralSolverHelpers.hpp"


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

   EXPECT_EQ(StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet), expected);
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
       21, 22, 23, 
       0,  1,  2,   
       12, 13, 14,  
       6,  7,  8    
   };

   EXPECT_EQ(
       StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet),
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
       StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet);

   EXPECT_EQ(dofs[0], 21); 
   EXPECT_EQ(dofs[1], 22);  
   EXPECT_EQ(dofs[2], 23); 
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
       StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tet),
       std::out_of_range
   );
}

TEST(PointIndexLookup, GivenMeshPointCloud_WhenLookingUpEachPoint_ExpectItsCloudIndex)
{
   auto mesh = make_unit_cube_mesh();
   const auto& nodes = mesh->get_point_cloud();

   ASSERT_EQ(nodes.size(), 8);

   for (std::size_t i = 0; i < nodes.size(); ++i)
   {
       auto node = nodes[i];
       EXPECT_EQ(mesh->lookup_point_index(node), static_cast<int>(i));
   }
}

TEST(GlobalDegreesOfFreedom, GivenTwoTetrahedraSharingNodes_WhenComputingGlobalDofs_ExpectSharedNodesToMatch)
{
   auto mesh = make_unit_cube_mesh();
   const auto& nodes = mesh->get_point_cloud();

   Tetrahedron tetA{std::vector<std::shared_ptr<Point>>{
       nodes[0], nodes[1], nodes[2], nodes[4]
   }};

   Tetrahedron tetB{std::vector<std::shared_ptr<Point>>{
       nodes[7], nodes[4], nodes[1], nodes[2]
   }};

   const auto dofsA = StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tetA);
   const auto dofsB = StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(*mesh, tetB);

   EXPECT_EQ(dofsA[3], dofsB[6]);
   EXPECT_EQ(dofsA[4], dofsB[7]);
   EXPECT_EQ(dofsA[5], dofsB[8]);
   EXPECT_EQ(dofsA[6], dofsB[9]);
   EXPECT_EQ(dofsA[7], dofsB[10]);
   EXPECT_EQ(dofsA[8], dofsB[11]);
   EXPECT_EQ(dofsA[9], dofsB[3]);
   EXPECT_EQ(dofsA[10], dofsB[4]);
   EXPECT_EQ(dofsA[11], dofsB[5]);
}
