#include "gtest/gtest.h"
#include "Mesher.hpp"
#include "Mesh.hpp"
#include "primitives3d/Cube.hpp"
#include "loads/PointLoad.hpp"
#include "SolverHelpers.hpp"
#include <memory>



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