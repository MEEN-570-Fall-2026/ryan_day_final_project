#include "gtest/gtest.h"
#include "primitives3d/Cube.hpp"
#include "mesher.hpp"
#include "materials/IsotropicMaterial.hpp"
#include "StructuralSolver.hpp"
#include "solutions/Solution.hpp"
#include "solutions/StructuralSolution.hpp"
#include "constraints/structural/StructuralPointConstraint.hpp"
#include "loads/PointLoad.hpp"


TEST(StructuralSolver, GivenConfiguredMesh_WhenSolving_ReturnsStructuralSolution)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;

    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    IsotropicMaterial material;
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(200);
    solver.assign_material_to_mesh(mesh, material);
    
    solver.add_constraint_to_mesh(
        mesh,
        StructuralPointConstraint{Point(-0.5, -0.5, -0.5), 0, 0, 0}
    );
    solver.add_constraint_to_mesh(
        mesh,
        StructuralPointConstraint{Point(-0.5, -0.5, 0.5), 0, 0, std::nullopt}
    );
    solver.add_constraint_to_mesh(
        mesh,
        StructuralPointConstraint{Point(-0.5, 0.5, 0.5), 0, std::nullopt, std::nullopt}
    );
    solver.add_load_to_mesh(
        mesh,
        PointLoad{Point(-0.5, 0, -0.5), 100, 100, 100}
    );

    std::vector<std::unique_ptr<Solution>> solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1);

    const auto* structuralSolution = dynamic_cast<const StructuralSolution*>(solutions[0].get());

    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd& displacements = structuralSolution->get_displacements();

    EXPECT_EQ(displacements.size(), mesh->get_point_cloud().size() * 3);
    EXPECT_TRUE(displacements.allFinite());
}