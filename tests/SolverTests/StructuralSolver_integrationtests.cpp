#include "gtest/gtest.h"
#include "primitives3d/Cube.hpp"
#include "mesher.hpp"
#include "materials/IsotropicMaterial.hpp"
#include "StructuralSolver.hpp"
#include "solutions/Solution.hpp"
#include "solutions/StructuralSolution.hpp"
#include "constraints/structural/StructuralPointConstraint.hpp"
#include "loads/PointLoad.hpp"
#include <array>
#include <algorithm>
#include "UnboundedPointException.hpp"
#include <cmath>

namespace
{
    void configure_material_and_supports(
        StructuralSolver& solver,
        const std::shared_ptr<Mesh>& mesh,
        double firstNodeXDisplacement = 0.0)
    {
        IsotropicMaterial material;
        material.set_poissons_ratio(0.25);
        material.set_modulus_of_elasticity(200.0);
        solver.assign_material_to_mesh(mesh, material);

        solver.add_constraint_to_mesh(
            mesh,
            StructuralPointConstraint{
                Point(-0.5, -0.5, -0.5), firstNodeXDisplacement, 0.0, 0.0
            }
        );
        solver.add_constraint_to_mesh(
            mesh,
            StructuralPointConstraint{
                Point(-0.5, -0.5, 0.5), 0.0, 0.0, std::nullopt
            }
        );
        solver.add_constraint_to_mesh(
            mesh,
            StructuralPointConstraint{
                Point(-0.5, 0.5, 0.5), 0.0, std::nullopt, std::nullopt
            }
        );
    }

    double solve_cantilever_and_get_tip_displacement(
        double elementSizeY,
        double elementSizeZ)
    {
        constexpr double beamLength = 10.0;
        constexpr double beamHeight = 1.0;
        constexpr double beamWidth = 1.0;
        constexpr double youngsModulus = 200.0;
        constexpr double poissonsRatio = 0.25;
        constexpr double totalLoad = 1e-3;
        constexpr double tolerance = 1e-12;

        Cube beam{beamLength, beamHeight, beamWidth};
        Mesher mesher;
        auto mesh = mesher.create_mesh(beam, 1.0, elementSizeY, elementSizeZ);
        StructuralSolver solver{mesher};

        IsotropicMaterial material;
        material.set_modulus_of_elasticity(youngsModulus);
        material.set_poissons_ratio(poissonsRatio);
        solver.assign_material_to_mesh(mesh, material);

        const double fixedFaceX = -beamLength / 2.0;
        const double loadedFaceX = beamLength / 2.0;
        std::vector<std::shared_ptr<Point>> loadedFaceNodes;

        for (const auto& node : mesh->get_point_cloud())
        {
            if (std::abs(node->x() - fixedFaceX) < tolerance)
            {
                solver.add_constraint_to_mesh(
                    mesh,
                    StructuralPointConstraint{*node, 0.0, 0.0, 0.0}
                );
            }

            if (std::abs(node->x() - loadedFaceX) < tolerance)
            {
                loadedFaceNodes.push_back(node);
            }
        }

        if (loadedFaceNodes.empty()) {
            throw std::runtime_error("No nodes found on the cantilever's loaded face");
        }

        const double loadPerNode =
            totalLoad / static_cast<double>(loadedFaceNodes.size());

        for (const auto& node : loadedFaceNodes)
        {
            PointLoad load{*node, 0.0, -loadPerNode, 0.0};
            solver.add_load_to_mesh(mesh, load);
        }

        auto solutions = solver.solve();
        if (solutions.size() != 1) {
            throw std::runtime_error("Expected one cantilever solution");
        }

        const auto* solution =
            dynamic_cast<const StructuralSolution*>(solutions[0].get());
        if (solution == nullptr) {
            throw std::runtime_error("Solution is not a StructuralSolution");
        }

        const Eigen::VectorXd displacements = solution->get_displacements();

        double averageTipDisplacementY = 0.0;
        for (const auto& node : loadedFaceNodes)
        {
            const int nodeIndex = mesh->lookup_point_index(node);
            averageTipDisplacementY += displacements[3 * nodeIndex + 1];
        }

        return averageTipDisplacementY /
            static_cast<double>(loadedFaceNodes.size());
    }
}

TEST(StructuralSolver, GivenConfiguredMesh_WhenSolving_ReturnsStructuralSolution)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;

    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, mesh);

    std::vector<std::unique_ptr<Solution>> solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1);

    const auto* structuralSolution = dynamic_cast<const StructuralSolution*>(solutions[0].get());

    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd& displacements = structuralSolution->get_displacements();

    EXPECT_EQ(displacements.size(), mesh->get_point_cloud().size() * 3);
    EXPECT_TRUE(displacements.allFinite());
}

TEST(StructuralSolver, GivenLoadedAndSupportedMesh_WhenSolving_ExpectNonzeroResponseAndReactions)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, mesh);

    PointLoad load{Point(-0.5, 0.0, -0.5), 100.0, 100.0, 100.0};
    solver.add_load_to_mesh(mesh, load);

    auto solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1u);
    const auto* structuralSolution =
        dynamic_cast<const StructuralSolution*>(solutions[0].get());
    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd displacements = structuralSolution->get_displacements();
    const Eigen::VectorXd reactions = structuralSolution->get_reaction_forces();

    ASSERT_EQ(displacements.size(), 24);
    ASSERT_EQ(reactions.size(), 24);
    EXPECT_TRUE(displacements.allFinite());
    EXPECT_TRUE(reactions.allFinite());
    EXPECT_GT(displacements.norm(), 0.0);
    EXPECT_GT(reactions.norm(), 0.0);

    for (int dof : std::array<int, 6>{0, 1, 2, 12, 13, 18}) {
        EXPECT_NEAR(displacements[dof], 0.0, 1e-12);
    }
}

TEST(StructuralSolver, GivenSupportedMeshWithNoLoads_WhenSolving_ExpectZeroResponse)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, mesh);

    auto solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1u);
    const auto* structuralSolution =
        dynamic_cast<const StructuralSolution*>(solutions[0].get());
    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd displacements = structuralSolution->get_displacements();
    const Eigen::VectorXd reactions = structuralSolution->get_reaction_forces();
    const auto strains = structuralSolution->get_strains();
    const auto stresses = structuralSolution->get_stresses();

    ASSERT_EQ(displacements.size(), 24);
    ASSERT_EQ(reactions.size(), 24);
    ASSERT_EQ(strains.size(), mesh->get_all_tets().size());
    ASSERT_EQ(stresses.size(), mesh->get_all_tets().size());

    EXPECT_NEAR(displacements.norm(), 0.0, 1e-12);
    EXPECT_NEAR(reactions.norm(), 0.0, 1e-12);

    for (const auto& strain : strains) {
        EXPECT_NEAR(strain.norm(), 0.0, 1e-12);
    }
    for (const auto& stress : stresses) {
        EXPECT_NEAR(stress.norm(), 0.0, 1e-12);
    }
}

TEST(StructuralSolver, GivenNonzeroPrescribedDisplacement_WhenSolving_ExpectValueInGlobalVector)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, mesh, 0.01);

    auto solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1u);
    const auto* structuralSolution =
        dynamic_cast<const StructuralSolution*>(solutions[0].get());
    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd displacements = structuralSolution->get_displacements();

    ASSERT_EQ(displacements.size(), 24);
    EXPECT_TRUE(displacements.allFinite());
    EXPECT_NEAR(displacements[0], 0.01, 1e-12);
}

TEST(StructuralSolver, GivenDoubledLoad_WhenSolving_ExpectDoubledDisplacementsAndReactions)
{
    Cube cube{1.0, 1.0, 1.0};

    Mesher mesher1;
    auto mesh1 = mesher1.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver1{mesher1};
    configure_material_and_supports(solver1, mesh1);

    PointLoad load1{Point(-0.5, 0.0, -0.5), 100.0, 100.0, 100.0};
    solver1.add_load_to_mesh(mesh1, load1);

    auto solutions1 = solver1.solve();
    ASSERT_EQ(solutions1.size(), 1u);

    const auto* solution1 =
        dynamic_cast<const StructuralSolution*>(solutions1[0].get());
    ASSERT_NE(solution1, nullptr);

    const Eigen::VectorXd displacements1 = solution1->get_displacements();
    const Eigen::VectorXd reactions1 = solution1->get_reaction_forces();


    Mesher mesher2;
    auto mesh2 = mesher2.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver2{mesher2};
    configure_material_and_supports(solver2, mesh2);

    PointLoad load2{Point(-0.5, 0.0, -0.5), 200.0, 200.0, 200.0};
    solver2.add_load_to_mesh(mesh2, load2);

    auto solutions2 = solver2.solve();
    ASSERT_EQ(solutions2.size(), 1u);

    const auto* solution2 =
        dynamic_cast<const StructuralSolution*>(solutions2[0].get());
    ASSERT_NE(solution2, nullptr);

    const Eigen::VectorXd displacements2 = solution2->get_displacements();
    const Eigen::VectorXd reactions2 = solution2->get_reaction_forces();

    ASSERT_EQ(displacements1.size(), displacements2.size());
    ASSERT_EQ(reactions1.size(), reactions2.size());

    EXPECT_TRUE(displacements1.allFinite());
    EXPECT_TRUE(displacements2.allFinite());
    EXPECT_TRUE(reactions1.allFinite());
    EXPECT_TRUE(reactions2.allFinite());

    EXPECT_GT(displacements1.norm(), 0.0);
    EXPECT_NEAR((displacements2 - 2.0 * displacements1).norm(), 0.0, 1e-8);
    EXPECT_NEAR((reactions2 - 2.0 * reactions1).norm(), 0.0, 1e-8);
}

TEST(StructuralSolver, GivenTwoMeshesWithLoadOnOne_WhenSolving_ReturnsSeparateSolutions)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;

    auto loadedMesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    auto unloadedMesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);

    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, loadedMesh);
    configure_material_and_supports(solver, unloadedMesh);

    PointLoad load{Point(-0.5, 0.0, -0.5), 100.0, 100.0, 100.0};
    solver.add_load_to_mesh(loadedMesh, load);

    auto solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 2u);

    const auto* loadedSolution =
        dynamic_cast<const StructuralSolution*>(solutions[0].get());
    const auto* unloadedSolution =
        dynamic_cast<const StructuralSolution*>(solutions[1].get());

    ASSERT_NE(loadedSolution, nullptr);
    ASSERT_NE(unloadedSolution, nullptr);

    const Eigen::VectorXd loadedDisplacements =
        loadedSolution->get_displacements();
    const Eigen::VectorXd unloadedDisplacements =
        unloadedSolution->get_displacements();

    ASSERT_EQ(loadedDisplacements.size(), 24);
    ASSERT_EQ(unloadedDisplacements.size(), 24);

    EXPECT_TRUE(loadedDisplacements.allFinite());
    EXPECT_TRUE(unloadedDisplacements.allFinite());
    EXPECT_GT(loadedDisplacements.norm(), 0.0);
    EXPECT_NEAR(unloadedDisplacements.norm(), 0.0, 1e-12);
}

TEST(StructuralSolver, GivenLoadedSupportedMesh_WhenSolving_ExpectReactionsToBalanceAppliedLoad)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, mesh);

    PointLoad load{Point(-0.5, 0.0, -0.5), 100.0, 100.0, 100.0};
    solver.add_load_to_mesh(mesh, load);

    auto solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1u);
    const auto* structuralSolution =
        dynamic_cast<const StructuralSolution*>(solutions[0].get());
    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd reactions =
        structuralSolution->get_reaction_forces();

    ASSERT_EQ(reactions.size(), 24);
    ASSERT_TRUE(reactions.allFinite());

    Eigen::Vector3d totalReaction = Eigen::Vector3d::Zero();
    for (Eigen::Index dof = 0; dof < reactions.size(); ++dof) {
        totalReaction[dof % 3] += reactions[dof];
    }

    EXPECT_NEAR(totalReaction.x() + 100.0, 0.0, 1e-6);
    EXPECT_NEAR(totalReaction.y() + 100.0, 0.0, 1e-6);
    EXPECT_NEAR(totalReaction.z() + 100.0, 0.0, 1e-6);
}

TEST(StructuralSolver, GivenUnderconstrainedMesh_WhenSolving_ExpectSolverFailure)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    IsotropicMaterial material;
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(200.0);
    solver.assign_material_to_mesh(mesh, material);

    solver.add_constraint_to_mesh(
        mesh,
        StructuralPointConstraint{Point(-0.5, -0.5, -0.5), 0.0, 0.0, 0.0}
    );

    PointLoad load{Point(0.5, -0.5, -0.5), 1.0, 0.0, 0.0};
    solver.add_load_to_mesh(mesh, load);

    EXPECT_THROW(solver.solve(), std::runtime_error);
}

TEST(StructuralSolver, GivenLoadOutsideMesh_WhenSolving_ExpectUnboundedPointException)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, mesh);

    PointLoad load{Point(10.0, 10.0, 10.0), 1.0, 0.0, 0.0};
    solver.add_load_to_mesh(mesh, load);

    EXPECT_THROW(solver.solve(), UnboundedPointException);
}

TEST(StructuralSolver, GivenConstraintOutsideMesh_WhenSolving_ExpectUnboundedPointException)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    StructuralSolver solver{mesher};

    configure_material_and_supports(solver, mesh);

    solver.add_constraint_to_mesh(
        mesh,
        StructuralPointConstraint{
            Point(10.0, 10.0, 10.0), 0.0, 0.0, 0.0
        }
    );

    EXPECT_THROW(solver.solve(), UnboundedPointException);
}

TEST(StructuralSolver, GivenAffineBoundaryDisplacements_WhenSolving_ExpectExactPatchSolution)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    auto mesh = mesher.create_mesh(cube, 0.5, 0.5, 0.5);
    StructuralSolver solver{mesher};

    IsotropicMaterial material;
    material.set_poissons_ratio(0.25);
    material.set_modulus_of_elasticity(200.0);
    solver.assign_material_to_mesh(mesh, material);

    const auto& nodes = mesh->get_point_cloud();
    constexpr double boundaryTolerance = 1e-12;
    constexpr double axialStrain = 0.001;
    constexpr double xTranslation = 0.01;

    std::shared_ptr<Point> centerNode;

    for (const auto& node : nodes)
    {
        const double x = node->x();
        const double y = node->y();
        const double z = node->z();

        const bool isBoundaryNode =
            std::abs(std::abs(x) - 0.5) < boundaryTolerance ||
            std::abs(std::abs(y) - 0.5) < boundaryTolerance ||
            std::abs(std::abs(z) - 0.5) < boundaryTolerance;

        if (isBoundaryNode)
        {
            solver.add_constraint_to_mesh(
                mesh,
                StructuralPointConstraint{
                    Point(x, y, z),
                    axialStrain * x + xTranslation,
                    0.0,
                    0.0
                }
            );
        }
        else
        {
            centerNode = node;
        }
    }

    ASSERT_NE(centerNode, nullptr);

    const int centerNodeIndex = mesh->lookup_point_index(centerNode);

    auto solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1u);
    const auto* structuralSolution =
        dynamic_cast<const StructuralSolution*>(solutions[0].get());
    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd displacements =
        structuralSolution->get_displacements();
    const auto strains = structuralSolution->get_strains();
    const auto stresses = structuralSolution->get_stresses();

    ASSERT_EQ(displacements.size(),
              static_cast<Eigen::Index>(nodes.size() * 3));
    ASSERT_EQ(strains.size(), mesh->get_all_tets().size());
    ASSERT_EQ(stresses.size(), mesh->get_all_tets().size());

    EXPECT_TRUE(displacements.allFinite());

    EXPECT_NEAR(displacements[3 * centerNodeIndex],     xTranslation, 1e-8);
    EXPECT_NEAR(displacements[3 * centerNodeIndex + 1], 0.0,          1e-8);
    EXPECT_NEAR(displacements[3 * centerNodeIndex + 2], 0.0,          1e-8);

    Eigen::Matrix<double, 6, 1> expectedStrain;
    expectedStrain << axialStrain, 0.0, 0.0, 0.0, 0.0, 0.0;

    Eigen::Matrix<double, 6, 1> expectedStress;
    expectedStress << 0.24, 0.08, 0.08, 0.0, 0.0, 0.0;

    for (std::size_t i = 0; i < strains.size(); ++i)
    {
        EXPECT_TRUE(strains[i].isApprox(expectedStrain, 1e-8));
        EXPECT_TRUE(stresses[i].isApprox(expectedStress, 1e-8));
    }
}

TEST(StructuralSolver, GivenCantileverBeamWithEndLoad_WhenSolving_ExpectApproximateTipDeflection)
{
    constexpr double beamLength = 10.0;
    constexpr double beamHeight = 1.0; // Dimension in the load direction (y)
    constexpr double beamWidth = 1.0;  // Dimension in z
    constexpr double youngsModulus = 200.0;
    constexpr double poissonsRatio = 0.25;
    constexpr double totalLoad = 1e-3;
    constexpr double boundaryTolerance = 1e-12;

    Cube beam{beamLength, beamHeight, beamWidth};
    Mesher mesher;

    // 10 elements along the beam and 4 across each cross-section dimension.
    auto mesh = mesher.create_mesh(beam, 0.3, 0.25, 0.25);
    StructuralSolver solver{mesher};

    IsotropicMaterial material;
    material.set_modulus_of_elasticity(youngsModulus);
    material.set_poissons_ratio(poissonsRatio);
    solver.assign_material_to_mesh(mesh, material);

    const double fixedFaceX = -beamLength / 2.0;
    const double loadedFaceX = beamLength / 2.0;
    const auto& nodes = mesh->get_point_cloud();

    std::vector<std::shared_ptr<Point>> loadedFaceNodes;

    for (const auto& node : nodes)
    {
        if (std::abs(node->x() - fixedFaceX) < boundaryTolerance)
        {
            solver.add_constraint_to_mesh(
                mesh,
                StructuralPointConstraint{*node, 0.0, 0.0, 0.0}
            );
        }

        if (std::abs(node->x() - loadedFaceX) < boundaryTolerance)
        {
            loadedFaceNodes.push_back(node);
        }
    }

    ASSERT_FALSE(loadedFaceNodes.empty());

    const double loadPerNode =
        totalLoad / static_cast<double>(loadedFaceNodes.size());

    for (const auto& node : loadedFaceNodes)
    {
        PointLoad load{*node, 0.0, -loadPerNode, 0.0};
        solver.add_load_to_mesh(mesh, load);
    }

    auto solutions = solver.solve();

    ASSERT_EQ(solutions.size(), 1u);
    const auto* structuralSolution =
        dynamic_cast<const StructuralSolution*>(solutions[0].get());
    ASSERT_NE(structuralSolution, nullptr);

    const Eigen::VectorXd displacements =
        structuralSolution->get_displacements();

    ASSERT_EQ(displacements.size(),
              static_cast<Eigen::Index>(nodes.size() * 3));
    ASSERT_TRUE(displacements.allFinite());

    double averageTipDisplacementY = 0.0;
    for (const auto& node : loadedFaceNodes)
    {
        const int nodeIndex = mesh->lookup_point_index(node);
        averageTipDisplacementY += displacements[3 * nodeIndex + 1];
    }
    averageTipDisplacementY /= static_cast<double>(loadedFaceNodes.size());

    const double secondMomentOfArea =
        beamWidth * std::pow(beamHeight, 3) / 12.0;
    const double analyticalTipDeflection =
        totalLoad * std::pow(beamLength, 3) /
        (3.0 * youngsModulus * secondMomentOfArea);

    EXPECT_LT(averageTipDisplacementY, 0.0);
    EXPECT_NEAR(
        averageTipDisplacementY,
        -analyticalTipDeflection,
        0.30 * analyticalTipDeflection
    );
}

TEST(StructuralSolver, GivenCantileverBeam_WhenRefiningMesh_ExpectTipDeflectionErrorToDecrease)
{
    constexpr double beamLength = 10.0;
    constexpr double beamHeight = 1.0;
    constexpr double beamWidth = 1.0;
    constexpr double youngsModulus = 200.0;
    constexpr double totalLoad = 1e-3;

    const double secondMomentOfArea =
        beamWidth * std::pow(beamHeight, 3) / 12.0;
    const double analyticalTipDeflection =
        -totalLoad * std::pow(beamLength, 3) /
        (3.0 * youngsModulus * secondMomentOfArea);

    const double coarseTipDisplacement =
        solve_cantilever_and_get_tip_displacement(0.5, 0.5);
    const double fineTipDisplacement =
        solve_cantilever_and_get_tip_displacement(0.25, 0.25);

    const double coarseError =
        std::abs(coarseTipDisplacement - analyticalTipDeflection);
    const double fineError =
        std::abs(fineTipDisplacement - analyticalTipDeflection);

    EXPECT_LT(fineError, coarseError)
        << "Coarse tip displacement: " << coarseTipDisplacement
        << ", fine tip displacement: " << fineTipDisplacement
        << ", analytical estimate: " << analyticalTipDeflection;
}