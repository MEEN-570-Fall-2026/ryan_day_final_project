#include "gtest/gtest.h"
#include "primitives3d/Cube.hpp"
#include "Mesher.hpp"
#include "Mesh.hpp"
#include <memory>
#include "constraints/structural/StructuralPointConstraint.hpp"
#include "SolverHelpers.hpp"
#include "StructuralSolverHelpers.hpp"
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

        return StructuralSolverHelpers::create_constrained_dof_map(
            *mesh, solver.get_mesh_constraints(mesh));
    }
}

TEST(ConstrainedDofMap, GivenAMeshAndConstraintInAllDirections_WhenCreatingPerscribedConstraints_ExpectConstrainedDOFMapCreatedCorrectly)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    StructuralSolver solver{mesher};
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> nodes = mesh->get_point_cloud();
    StructuralPointConstraint constraint{*nodes[0], 0, 0, 0};
    solver.add_constraint_to_mesh(mesh, constraint);
    solver.allign_constraints();
    
    std::map<int, double> actual = StructuralSolverHelpers::create_constrained_dof_map(*mesh, solver.get_mesh_constraints(mesh));

    std::map<int, double> expected = {
        {0, 0},
        {1, 0},
        {2, 0}
    };

    ASSERT_EQ(actual, expected);
}

TEST(ConstrainedDofMap, GivenAMeshAndConstraintInTwoDirections_WhenCreatingPerscribedConstraints_ExpectConstrainedDOFMapCreatedCorrectly)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    StructuralSolver solver{mesher};
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> nodes = mesh->get_point_cloud();
    StructuralPointConstraint constraint{*nodes[0], 1, std::nullopt, 0.5};
    solver.add_constraint_to_mesh(mesh, constraint);
    solver.allign_constraints();
    
    std::map<int, double> actual = StructuralSolverHelpers::create_constrained_dof_map(*mesh, solver.get_mesh_constraints(mesh));

    std::map<int, double> expected = {
        {0, 1},
        {2, 0.5}
    };

    ASSERT_EQ(actual, expected);
}

TEST(ConstrainedDofMap, GivenAMeshAndConstraintNoDirections_WhenCreatingPerscribedConstraints_ExpectConstrainedDOFMapCreatedCorrectly)
{
    Cube cube{1, 1, 1};
    Mesher mesher;
    StructuralSolver solver{mesher};
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1, 1, 1);
    std::vector<std::shared_ptr<Point>> nodes = mesh->get_point_cloud();
    StructuralPointConstraint constraint{*nodes[0], std::nullopt, std::nullopt, std::nullopt};
    solver.add_constraint_to_mesh(mesh, constraint);
    solver.allign_constraints();
    
    std::map<int, double> actual = StructuralSolverHelpers::create_constrained_dof_map(*mesh, solver.get_mesh_constraints(mesh));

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

TEST(ConstrainedDofMap, GivenConflictingValuesForSameDof_WhenCreatingMap_ExpectInvalidArgument)
{
    auto mesh = make_unit_mesh();
    auto& nodes = mesh->get_point_cloud();

    std::vector<StructuralPointConstraint> constraints{
        StructuralPointConstraint{*nodes[0], 1.0, std::nullopt, std::nullopt},
        StructuralPointConstraint{*nodes[0], 2.0, std::nullopt, std::nullopt}
    };

    EXPECT_THROW(
        make_constraint_map(mesh, constraints),
        OverlappingConstraintException
    );
}

TEST(FreeDofList, GivenPartiallyConstrainedDofs_WhenCreatingList_ExpectOnlyUnconstrainedDofs)
{
    int totalDofs = 9;
    std::map<int, double> prescribedDofs{
        {0, 0.0},
        {2, 0.25},
        {7, -0.5}
    };
    std::vector<int> actual = StructuralSolverHelpers::create_free_dofs_list(totalDofs, prescribedDofs);
    std::vector<int> expected{1, 3, 4, 5, 6, 8};
    EXPECT_EQ(actual, expected);
}

TEST(FreeDofList, GivenNoConstraints_WhenCreatingList_ExpectAllDofsFree)
{
    std::map<int, double> prescribedDofs;
    std::vector<int> expected{0, 1, 2, 3, 4, 5};

    auto actual = StructuralSolverHelpers::create_free_dofs_list(6, prescribedDofs);

    EXPECT_EQ(actual, expected);
}

TEST(FreeDofList, GivenEveryDofConstrained_WhenCreatingList_ExpectEmptyList)
{
    std::map<int, double> prescribedDofs{
        {0, 0.0}, {1, 0.0}, {2, 0.0},
        {3, 0.0}, {4, 0.0}, {5, 0.0}
    };

    auto actual = StructuralSolverHelpers::create_free_dofs_list(6, prescribedDofs);

    EXPECT_TRUE(actual.empty());
}

TEST(FreeDofList, GivenFirstAndLastDofsConstrained_WhenCreatingList_ExpectInteriorDofs)
{
    std::map<int, double> prescribedDofs{
        {0, 0.0},
        {5, 0.25}
    };
    std::vector<int> expected{1, 2, 3, 4};

    auto actual = StructuralSolverHelpers::create_free_dofs_list(6, prescribedDofs);

    EXPECT_EQ(actual, expected);
}

TEST(FreeDofList, GivenZeroTotalDofsAndNoConstraints_WhenCreatingList_ExpectEmptyList)
{
    std::map<int, double> prescribedDofs;

    auto actual = StructuralSolverHelpers::create_free_dofs_list(0, prescribedDofs);

    EXPECT_TRUE(actual.empty());
}