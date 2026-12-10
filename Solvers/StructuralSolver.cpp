#include "StructuralSolver.hpp"
#include "SolverHelpers.hpp"
#include "StructuralSolverHelpers.hpp"
#include <Eigen/Dense>
#include "solutions/StructuralSolution.hpp"

StructuralSolver::StructuralSolver(Mesher& mesher) : Solver{mesher}
{
    for (std::shared_ptr<Mesh> meshPtr : mesher.get_meshes()) {
        meshLoads[meshPtr] = std::vector<PointLoad>();
    }
}

void StructuralSolver::add_load_to_mesh(std::shared_ptr<Mesh> meshSharedPtr, const PointLoad& load)
{
    meshLoads[meshSharedPtr].push_back(load);
}

std::vector<PointLoad> StructuralSolver::get_loads_from_mesh(std::shared_ptr<Mesh> meshSharedPtr)
{
    return meshLoads[meshSharedPtr];
}

std::vector<std::shared_ptr<Solution>> StructuralSolver::solve()
{
    allign_constraints();
    std::vector<std::shared_ptr<Solution>> solutions;
    for (std::shared_ptr<Mesh> mesh : mesher.get_meshes())
    {
        solutions.push_back(solve_single_mesh(mesh));
    }
    return solutions;
}

std::shared_ptr<Solution> StructuralSolver::solve_single_mesh(std::shared_ptr<Mesh> mesh)
{
    std::vector<Tetrahedron> tets = mesh->get_all_tets();
    IsotropicMaterial material = get_mesh_material(mesh);
    std::vector<Eigen::Matrix<double, 12, 12>> elementStiffnessMatrices;
    for (Tetrahedron tet : tets)
    {
        elementStiffnessMatrices.push_back(StructuralSolverHelpers::compute_element_stiffness_matrix(tet, material));
    }
    Eigen::SparseMatrix<double> globalStiffnessMatrix = StructuralSolverHelpers::assemble_global_stiffness_matrix(*mesh, tets, elementStiffnessMatrices);
    std::vector<PointLoad> loads = get_loads_from_mesh(mesh);
    Eigen::VectorXd globalForceVector = StructuralSolverHelpers::get_global_force_vector(loads, *mesh);
    std::vector<std::shared_ptr<PointConstraint>> constraints = get_mesh_constraints(mesh);
    std::map<int, double> constrainedDofs = StructuralSolverHelpers::create_constrained_dof_map(*mesh, constraints);
    Eigen::VectorXd fullDisplacementVector = solve_displacements(globalStiffnessMatrix, globalForceVector, constrainedDofs);
    ElementResponses responses = compute_element_responses(*mesh, tets, fullDisplacementVector, material);
    Eigen::VectorXd reactionForces = StructuralSolverHelpers::create_reaction_force_vector(globalStiffnessMatrix, fullDisplacementVector, globalForceVector, constrainedDofs);
    return std::make_unique<StructuralSolution>(tets, mesh, responses.strains, responses.stresses, reactionForces, fullDisplacementVector);
}

Eigen::VectorXd StructuralSolver::solve_displacements(Eigen::SparseMatrix<double>& stiffnessMatrix, Eigen::VectorXd& forceVector, std::map<int, double> constrainedDofs)
{
    std::vector<int> freeDofs = StructuralSolverHelpers::create_free_dofs_list(stiffnessMatrix.rows(), constrainedDofs);
    Eigen::SparseMatrix<double> freeStiffnessMatrix = StructuralSolverHelpers::create_free_stiffness_matrix(stiffnessMatrix, freeDofs);
    Eigen::VectorXd reducedForceVector = StructuralSolverHelpers::create_reduced_force_vector(stiffnessMatrix, forceVector, freeDofs, constrainedDofs);
    Eigen::VectorXd freeDisplacements = StructuralSolverHelpers::solve_for_free_displacements(freeStiffnessMatrix, reducedForceVector);
    return StructuralSolverHelpers::create_full_displacement_vector(stiffnessMatrix, freeDofs, freeDisplacements, constrainedDofs);
}

StructuralSolver::ElementResponses StructuralSolver::compute_element_responses(Mesh& mesh, const std::vector<Tetrahedron>& tetrahedra, const Eigen::VectorXd& displacements, IsotropicMaterial& material)
{
    ElementResponses responses;
    for (Tetrahedron tetrahedron : tetrahedra)
    {
        const auto dofs = StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(mesh, tetrahedron);
        Eigen::Matrix<double, 12, 1> elementDisplacements;
        for (int i = 0; i < dofs.size(); ++i)
        {
            elementDisplacements[static_cast<Eigen::Index>(i)] = displacements[dofs[i]];
        }
        responses.strains.push_back(StructuralSolverHelpers::compute_element_strain(tetrahedron, elementDisplacements));
        responses.stresses.push_back(StructuralSolverHelpers::compute_element_stress(tetrahedron, elementDisplacements, material));
    }
    return responses;
}

RuntimeValue StructuralSolver::invoke(const std::string &method, const std::vector<RuntimeValue> &args)
{
    if (method == "assign_material_to_mesh" && args.size() == 2)
    {
        std::shared_ptr<Mesh> mesh = args[0].as<std::shared_ptr<Mesh>>();
        auto materialObject = args[1].as<RuntimeValue::CADObjectPointer>();
        auto material = std::dynamic_pointer_cast<IsotropicMaterial>(materialObject);
        if (!material) {
            throw std::runtime_error("Expected an IsotropicMaterial");
        }
        assign_material_to_mesh(mesh, *material);
        return RuntimeValue{};
    }
    else if (method == "get_mesh_material" && args.size() == 1)
    {
        std::shared_ptr<Mesh> mesh = args[0].as<std::shared_ptr<Mesh>>();
        std::shared_ptr<IsotropicMaterial> material = std::make_shared<IsotropicMaterial>(get_mesh_material(mesh));
        return RuntimeValue{material};
    }
    else if (method == "add_constraint_to_mesh" && args.size() == 2)
    {
        std::shared_ptr<Mesh> mesh = args[0].as<std::shared_ptr<Mesh>>();
        auto structuralPointObject = args[1].as<RuntimeValue::CADObjectPointer>();
        auto constraint = std::dynamic_pointer_cast<StructuralPointConstraint>(structuralPointObject);
        if (!constraint) {
            throw std::runtime_error("Expected a Constraint!");
        }
        add_constraint_to_mesh(mesh, *constraint);
        return RuntimeValue{};
    }
    else if (method == "add_load_to_mesh" && args.size() == 2)
    {
        std::shared_ptr<Mesh> mesh = args[0].as<std::shared_ptr<Mesh>>();
        auto pointLoadObject = args[1].as<RuntimeValue::CADObjectPointer>();
        auto pointLoad = std::dynamic_pointer_cast<PointLoad>(pointLoadObject);
        if (!pointLoad) {
            throw std::runtime_error("Expected an IsotropicMaterial");
        }
        add_load_to_mesh(mesh, *pointLoad);
        return RuntimeValue{};
    }
    else if (method == "solve" && args.size() == 0)
    {
        std::vector<std::shared_ptr<Solution>> solutions = solve();
        return RuntimeValue{solutions};
    }
    throw std::runtime_error("Unknown method " + method + " with supplied arguments!");
}
