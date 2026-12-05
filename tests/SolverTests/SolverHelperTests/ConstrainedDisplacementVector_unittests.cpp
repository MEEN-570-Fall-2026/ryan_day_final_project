#include "gtest/gtest.h"
#include "primitives3d/Cube.hpp"
#include "Mesher.hpp"
#include "Mesh.hpp"
#include <memory>
#include "constraints/structural/StructuralPointConstraint.hpp"
#include "SolverHelpers.hpp"
#include <map>
#include "StructuralSolver.hpp"
#include "OverlappingConstraintException.hpp"

namespace
{
    std::shared_ptr<Mesh> make_unit_mesh()
    {
        Cube cube{1.0, 1.0, 1.0};
        Mesher mesher;
        return mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    }

    std::map<int, double> make_constraint_map(
        const std::shared_ptr<Mesh>& mesh,
        const std::vector<StructuralPointConstraint>& constraints)
    {
        Mesher mesher;
        StructuralSolver solver{mesher};

        for (const auto& constraint : constraints) {
            solver.add_constraint_to_mesh(mesh, constraint);
        }

        solver.allign_constraints();

        return SolverHelpers::create_constrained_dof_map(
            *mesh, solver.get_mesh_constraints(mesh));
    }
}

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

TEST(ConstrainedDofMap, GivenOnlyYConstrainedOnNodeZero_WhenCreatingMap_ExpectYGlobalDof)
{
    auto mesh = make_unit_mesh();
    const auto& nodes = mesh->get_point_cloud();

    std::vector<StructuralPointConstraint> constraints{
        StructuralPointConstraint{
            *nodes[0], std::nullopt, -2.0, std::nullopt
        }
    };

    const auto actual = make_constraint_map(mesh, constraints);
    const std::map<int, double> expected{{1, -2.0}};

    EXPECT_EQ(actual, expected);
}

TEST(ConstrainedDofMap, GivenConstraintOnLastMeshNode_WhenCreatingMap_ExpectCorrectGlobalDofs)
{
    auto mesh = make_unit_mesh();
    const auto& nodes = mesh->get_point_cloud();

    std::vector<StructuralPointConstraint> constraints{
        StructuralPointConstraint{
            *nodes[7], 0.0, std::nullopt, 0.5
        }
    };

    const auto actual = make_constraint_map(mesh, constraints);
    const std::map<int, double> expected{
        {21, 0.0},
        {23, 0.5}
    };

    EXPECT_EQ(actual, expected);
}

TEST(ConstrainedDofMap, GivenConstraintsOnDifferentNodes_WhenCreatingMap_ExpectBothConstraints)
{
    auto mesh = make_unit_mesh();
    const auto& nodes = mesh->get_point_cloud();

    std::vector<StructuralPointConstraint> constraints{
        StructuralPointConstraint{*nodes[0], 1.0, std::nullopt, std::nullopt},
        StructuralPointConstraint{*nodes[7], std::nullopt, -0.5, std::nullopt}
    };

    const auto actual = make_constraint_map(mesh, constraints);
    const std::map<int, double> expected{
        {0, 1.0},
        {22, -0.5}
    };

    EXPECT_EQ(actual, expected);
}

TEST(ConstrainedDofMap, GivenSeparateConstraintsOnSameNode_WhenCreatingMap_ExpectConstraintsCombined)
{
    auto mesh = make_unit_mesh();
    const auto& nodes = mesh->get_point_cloud();

    std::vector<StructuralPointConstraint> constraints{
        StructuralPointConstraint{*nodes[0], 1.0, std::nullopt, std::nullopt},
        StructuralPointConstraint{*nodes[0], std::nullopt, std::nullopt, 0.5}
    };

    const auto actual = make_constraint_map(mesh, constraints);
    const std::map<int, double> expected{
        {0, 1.0},
        {2, 0.5}
    };

    EXPECT_EQ(actual, expected);
}

TEST(ConstrainedDofMap, GivenRepeatedIdenticalConstraint_WhenCreatingMap_ExpectOneEntry)
{
    auto mesh = make_unit_mesh();
    const auto& nodes = mesh->get_point_cloud();

    std::vector<StructuralPointConstraint> constraints{
        StructuralPointConstraint{*nodes[0], 1.0, std::nullopt, std::nullopt},
        StructuralPointConstraint{*nodes[0], 1.0, std::nullopt, std::nullopt}
    };

    const auto actual = make_constraint_map(mesh, constraints);
    const std::map<int, double> expected{{0, 1.0}};

    EXPECT_EQ(actual, expected);
}

TEST(ConstrainedDofMap, GivenConflictingValuesForSameDof_WhenCreatingMap_ExpectInvalidArgument)
{
    auto mesh = make_unit_mesh();
    const auto& nodes = mesh->get_point_cloud();

    std::vector<StructuralPointConstraint> constraints{
        StructuralPointConstraint{*nodes[0], 1.0, std::nullopt, std::nullopt},
        StructuralPointConstraint{*nodes[0], 2.0, std::nullopt, std::nullopt}
    };

    EXPECT_THROW(
        make_constraint_map(mesh, constraints),
        OverlappingConstraintException
    );
}
