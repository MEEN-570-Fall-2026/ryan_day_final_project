#include "gtest/gtest.h"
#include "primitives3d/Cube.hpp"
#include "Mesher.hpp"
#include "Mesh.hpp"
#include <memory>
#include "constraints/structural/StructuralPointConstraint.hpp"
#include "SolverHelpers.hpp"
#include <map>
#include "StructuralSolver.hpp"

TEST(ConstrainedDisplacementVector, GivenAMeshAndConstraintInAllDirections_WhenCreatingPerscribedConstraints_ExpectConstrainedDOFMapCreatedCorrectly)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    StructuralSolver solver{mesher};
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> nodes = mesh->get_point_cloud();
    StructuralPointConstraint constraint{*nodes[0], 0, 0, 0};
    solver.add_constraint_to_mesh(mesh, constraint);
    solver.allign_constraints();
    
    std::map<int, double> actual = SolverHelpers::create_constrained_dof_map(*mesh, solver.get_mesh_constraints(mesh));

    std::map<int, double> expected = {
        {0, 0},
        {1, 0},
        {2, 0}
    };

    ASSERT_EQ(actual, expected);
}

TEST(ConstrainedDisplacementVector, GivenAMeshAndConstraintInTwoDirections_WhenCreatingPerscribedConstraints_ExpectConstrainedDOFMapCreatedCorrectly)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    StructuralSolver solver{mesher};
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> nodes = mesh->get_point_cloud();
    StructuralPointConstraint constraint{*nodes[0], 1, std::nullopt, 0.5};
    solver.add_constraint_to_mesh(mesh, constraint);
    solver.allign_constraints();
    
    std::map<int, double> actual = SolverHelpers::create_constrained_dof_map(*mesh, solver.get_mesh_constraints(mesh));

    std::map<int, double> expected = {
        {0, 1},
        {2, 0.5}
    };

    ASSERT_EQ(actual, expected);
}

TEST(ConstrainedDisplacementVector, GivenAMeshAndConstraintNoDirections_WhenCreatingPerscribedConstraints_ExpectConstrainedDOFMapCreatedCorrectly)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    StructuralSolver solver{mesher};
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> nodes = mesh->get_point_cloud();
    StructuralPointConstraint constraint{*nodes[0], std::nullopt, std::nullopt, std::nullopt};
    solver.add_constraint_to_mesh(mesh, constraint);
    solver.allign_constraints();
    
    std::map<int, double> actual = SolverHelpers::create_constrained_dof_map(*mesh, solver.get_mesh_constraints(mesh));

    ASSERT_EQ(actual.size(), 0);
}