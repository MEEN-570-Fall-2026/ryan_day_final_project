#include "gtest/gtest.h"
#include "Mesher.hpp"
#include "Mesh.hpp"
#include "Cube.hpp"
#include "loads/PointLoad.hpp"
#include "SolverHelpers.hpp"



TEST(GlobalForceVector, GivenAUnitMeshAndAPointLoadOnNode_WhenCreatingGlobalForceVectorToFirstPoint_ExpectLoadInFirstPortionOfMatrix)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> points = mesh->get_point_cloud();
    std::vector<PointLoad> loads;
    loads.push_back(PointLoad{*points[0], 1, 1, 1});

    std::vector<double> expectedForceVector = {
        1, 1, 1, 
        0, 0, 0,
        0, 0, 0,
        0, 0, 0
    };

    std::vector<double> actualForceVector = SolverHelpers::get_global_force_vector(loads, *mesh);
    
    EXPECT_EQ(actualForceVector.size(), expectedForceVector.size());
    for (int i = 0; i < expectedForceVector.size(); i++)
    {
        EXPECT_NEAR(actualForceVector[i], expectedForceVector[i], 1e-12);
    }
}