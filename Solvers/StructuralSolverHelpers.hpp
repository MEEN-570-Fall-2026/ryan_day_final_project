#ifndef STRUCTURALSOLVERHELPERS
#define STRUCTURALSOLVERHELPERS

#include "Tetrahedron.hpp"
#include "Point.hpp"
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include <vector>
#include "materials/IsotropicMaterial.hpp"
#include "Mesh.hpp"
#include "loads/PointLoad.hpp"
#include "constraints/structural/StructuralPointConstraint.hpp"

namespace StructuralSolverHelpers {
    Eigen::Matrix<double, 6, 12> compute_strain_displacement_matrix(Tetrahedron& tet);
    Eigen::Matrix<double, 12, 12> compute_element_stiffness_matrix(Tetrahedron& tet, const IsotropicMaterial& material);
    Eigen::SparseMatrix<double> assemble_global_stiffness_matrix(Mesh& mesh, std::vector<Tetrahedron> tets, std::vector<Eigen::Matrix<double, 12, 12>>& elementStiffnesses);

    std::array<int, 12> compute_global_3_degrees_of_freedom_array(Mesh& mesh, Tetrahedron& tet);

    Eigen::VectorXd get_global_force_vector(std::vector<PointLoad>& loads, Mesh& mesh);
    
    void check_throw_overlapping_constraint_exception(std::map<int, double>& constraintMap, StructuralPointConstraint& constraint, int mapConstraintIndex);
    void add_constraint_to_constraint_map(std::map<int, double>& constraintMap, StructuralPointConstraint& constraint, Mesh& mesh);
    std::map<int, double> create_constrained_dof_map(Mesh& mesh, const std::vector<std::shared_ptr<PointConstraint>>& constraints);
    std::vector<int> create_free_dofs_list(int totalDofs, std::map<int, double>& constrainedDofs);
    
    Eigen::SparseMatrix<double> create_free_stiffness_matrix(const Eigen::SparseMatrix<double>& globalStiffnessMatrix, const std::vector<int>& freeDofsList);
    Eigen::VectorXd create_reduced_force_vector(Eigen::SparseMatrix<double>& globalStiffnessMatrix, Eigen::VectorXd& globalForceVector, std::vector<int>& freeDofsList, std::map<int, double>& constrainedDegreesOfFreedom);
    
    Eigen::VectorXd solve_for_free_displacements(Eigen::SparseMatrix<double> freeStiffnessMatrix, Eigen::VectorXd reducedForce);
    Eigen::VectorXd create_full_displacement_vector(Eigen::SparseMatrix<double>& globalStiffnessMatrix, std::vector<int>& freeDofs, Eigen::VectorXd& freeDisplacements, std::map<int, double>& constrainedDofs);
    Eigen::VectorXd create_reaction_force_vector(Eigen::SparseMatrix<double>& globalStiffness, Eigen::VectorXd& displacements, Eigen::VectorXd& globalForce, std::map<int, double>& constrainedDofs);

    Eigen::Matrix<double, 6, 1> compute_element_strain(Tetrahedron& tet, Eigen::Matrix<double, 12, 1>& elementDisplacements);
    Eigen::Matrix<double, 6, 1> compute_element_stress(Tetrahedron& tet, Eigen::Matrix<double, 12, 1>& elementDisplacements, IsotropicMaterial& material);
};

#endif