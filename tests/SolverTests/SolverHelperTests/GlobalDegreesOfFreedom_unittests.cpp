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