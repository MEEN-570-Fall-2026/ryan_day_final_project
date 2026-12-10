#include "StructuralSolverHelpers.hpp"
#include "SolverHelpers.hpp"
#include "UnassignedConstraintException.hpp"
#include "OverlappingConstraintException.hpp"

Eigen::Matrix<double, 6, 12> StructuralSolverHelpers::compute_strain_displacement_matrix(Tetrahedron& tet)
{
    Eigen::Matrix<double, 6, 12> strainDisplacementMatrix;
    Eigen::Matrix3d inverseJacobianTranspose = SolverHelpers::compute_tet_inverse_jacobain_transpose(tet);
    std::array<Eigen::Vector3d, 4> gradients;
    gradients[1] = inverseJacobianTranspose.col(0);
    gradients[2] = inverseJacobianTranspose.col(1);
    gradients[3] = inverseJacobianTranspose.col(2);
    gradients[0] = -(gradients[1] + gradients[2] + gradients[3]);
    for (int i = 0; i < tet.get_vertices().size(); i++)
    {
        Eigen::Matrix<double, 6, 3> strainDisplacementSubmatrix;
        strainDisplacementSubmatrix <<
            gradients[i][0], 0, 0,
            0, gradients[i][1], 0,
            0, 0, gradients[i][2],
            gradients[i][1], gradients[i][0], 0,
            0, gradients[i][2], gradients[i][1],
            gradients[i][2], 0, gradients[i][0];
        strainDisplacementMatrix.block<6, 3>(0, 3 * i) = strainDisplacementSubmatrix;
    }
    return strainDisplacementMatrix;
}

Eigen::Matrix<double, 12, 12> StructuralSolverHelpers::compute_element_stiffness_matrix(Tetrahedron& tet, const IsotropicMaterial& material)
{
    Eigen::Matrix<double, 6, 12> strainDisplacementMatrix = compute_strain_displacement_matrix(tet);
    Eigen::Matrix<double, 6, 6> constitutiveMatrix = material.calculate_constitutive_matrix();
    return tet.get_volume() * strainDisplacementMatrix.transpose() * constitutiveMatrix * strainDisplacementMatrix;
}

std::array<int, 12> StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(Mesh& mesh, Tetrahedron& tet)
{
    std::array<int, 12> dof_array{};
    std::vector<std::shared_ptr<Point>> vertices = tet.get_vertices();
    for (int i = 0; i < vertices.size(); i++)
    {
        int pointIndex = mesh.lookup_point_index(vertices[i]);
        dof_array[3 * i] = 3 * pointIndex;
        dof_array[3 * i + 1] = 3 * pointIndex + 1;
        dof_array[3 * i + 2] = 3 * pointIndex + 2;
    }
    return dof_array;
}

Eigen::SparseMatrix<double> StructuralSolverHelpers::assemble_global_stiffness_matrix(Mesh& mesh, std::vector<Tetrahedron> tets, std::vector<Eigen::Matrix<double, 12, 12>>& elementStiffnesses)
{
    if (tets.size() != elementStiffnesses.size()) {
        throw std::invalid_argument("Each tetrahedron must have one element stiffness matrix");
    }
    const int totalDofs = 3 * mesh.get_point_cloud().size();
    std::vector<Eigen::Triplet<double>> triplets;
    for (int elementIndex = 0; elementIndex < tets.size(); ++elementIndex) 
    {
        const auto dofs = StructuralSolverHelpers::compute_global_3_degrees_of_freedom_array(mesh, tets[elementIndex]);
        const auto& elementStiffness = elementStiffnesses[elementIndex];
        for (int localRow = 0; localRow < 12; ++localRow) 
        {
            for (int localCol = 0; localCol < 12; ++localCol) 
            {
                triplets.emplace_back(
                    dofs[localRow],
                    dofs[localCol],
                    elementStiffness(localRow, localCol));
            }
        }
    }
    Eigen::SparseMatrix<double> globalStiffness(totalDofs, totalDofs);
    globalStiffness.setFromTriplets(triplets.begin(), triplets.end());
    globalStiffness.makeCompressed();
    return globalStiffness;
}

Eigen::VectorXd StructuralSolverHelpers::get_global_force_vector(std::vector<PointLoad>& loads, Mesh& mesh)
{
    std::vector<std::shared_ptr<Point>> nodes = mesh.get_point_cloud();
    Eigen::VectorXd globalForceVector = Eigen::VectorXd::Zero(nodes.size() * 3);
    for (PointLoad load : loads)
    {
        Point loadLocation = load.get_load_location();
        Tetrahedron tet = SolverHelpers::get_tetrahedron_encapsulating_point(mesh, loadLocation);
        std::map<std::shared_ptr<Point>, std::vector<double>> distributedVectors = SolverHelpers::distribute_vector_across_tet_vertices(tet, loadLocation, load.get_load_vector());
        for (const auto& [point, loadVector] : distributedVectors) {
            int loadNodeIndex = mesh.lookup_point_index(point);
            globalForceVector[loadNodeIndex * 3] += loadVector[0];
            globalForceVector[loadNodeIndex * 3 + 1] += loadVector[1];
            globalForceVector[loadNodeIndex * 3 + 2] += loadVector[2];
        }
    }
    return globalForceVector;
}

void StructuralSolverHelpers::check_throw_overlapping_constraint_exception(std::map<int, double>& constraintMap, StructuralPointConstraint& constraint, int mapConstraintIndex)
{
    try {
        if (constraintMap.contains(mapConstraintIndex) && constraint.get_x_displacement())
        {
            throw OverlappingConstraintException("X direction already constrained!");
        }
    }
    catch (UnassignedConstraintException) {}
    try {
        if (constraintMap.contains(mapConstraintIndex + 1) && constraint.get_y_displacement())
        {
            throw OverlappingConstraintException("Y direction already constrained!");
        }
    }
    catch (UnassignedConstraintException) {}
    try {
        if (constraintMap.contains(mapConstraintIndex + 2) && constraint.get_z_displacement())
        {
            throw OverlappingConstraintException("Z direction already constrained!");
        }
    }
    catch (UnassignedConstraintException) {}
}

void StructuralSolverHelpers::add_constraint_to_constraint_map(std::map<int, double>& constraintMap, StructuralPointConstraint& constraint, Mesh& mesh)
{
    int nodeIndex = mesh.lookup_point_index(constraint.get_constraint_location());
    check_throw_overlapping_constraint_exception(constraintMap, constraint, nodeIndex * 3);
    try {
        constraintMap[nodeIndex * 3] = constraint.get_x_displacement();
    } catch (UnassignedConstraintException){}
    try {
        constraintMap[nodeIndex * 3 + 1] = constraint.get_y_displacement();
    } catch (UnassignedConstraintException){}
    try {
        constraintMap[nodeIndex * 3 + 2] = constraint.get_z_displacement();
    } catch (UnassignedConstraintException){}
}

std::map<int, double> StructuralSolverHelpers::create_constrained_dof_map(Mesh& mesh, const std::vector<std::shared_ptr<PointConstraint>>& constraints)
{
    std::vector<std::shared_ptr<Point>> nodes = mesh.get_point_cloud();
    std::map<int, double> constrainedDofs;
    for (std::shared_ptr<PointConstraint> constraint : constraints)
    {
        auto structuralConstraint = std::dynamic_pointer_cast<StructuralPointConstraint>(constraint);
        if (!structuralConstraint)
        {
            throw std::invalid_argument("Expected a StructuralPointConstraint");
        }
        add_constraint_to_constraint_map(constrainedDofs, *structuralConstraint, mesh);
    }
    return constrainedDofs;
}

std::vector<int> StructuralSolverHelpers::create_free_dofs_list(int totalDofs, std::map<int, double>& constrainedDofs)
{
    std::vector<int> freeDofs;
    for (int i = 0; i < totalDofs; i++)
    {
        if (!constrainedDofs.contains(i)) 
        {
            freeDofs.push_back(i);
        }
    }
    return freeDofs;
}

Eigen::SparseMatrix<double> StructuralSolverHelpers::create_free_stiffness_matrix(const Eigen::SparseMatrix<double>& globalStiffnessMatrix, const std::vector<int>& freeDofsList)
{
    if (globalStiffnessMatrix.rows() != globalStiffnessMatrix.cols()) 
    {
        throw std::invalid_argument("Global stiffness matrix must be square");
    }
    std::vector<int> freeGlobalValues(static_cast<int>(globalStiffnessMatrix.rows()), -1);
    for (int i = 0; i < freeDofsList.size(); i++)
    {
        int dof = freeDofsList[i];
        if (dof >= globalStiffnessMatrix.cols() || dof < 0)
        {
            throw std::out_of_range("Degree of freedom outside of stiffness matrix!");
        }
        if (freeGlobalValues[dof] != -1)
        {
            throw std::invalid_argument("Duplicate degree of freedom!");
        }
        freeGlobalValues[dof] = i;
    }
    std::vector<Eigen::Triplet<double>> entries;
    for (int outer = 0; outer < globalStiffnessMatrix.outerSize(); ++outer) {
        for (Eigen::SparseMatrix<double>::InnerIterator entry(globalStiffnessMatrix, outer); entry; ++entry)
        {
            const int reducedRow = freeGlobalValues[entry.row()];
            const int reducedCol = freeGlobalValues[entry.col()];
            if (reducedRow >= 0 && reducedCol >= 0) {
                entries.emplace_back(reducedRow, reducedCol, entry.value());
            }
        }
    }
    Eigen::SparseMatrix<double> Kff(static_cast<Eigen::Index>(freeDofsList.size()), static_cast<Eigen::Index>(freeDofsList.size()));
    Kff.setFromTriplets(entries.begin(), entries.end());
    Kff.makeCompressed();
    return Kff;
}

Eigen::VectorXd StructuralSolverHelpers::create_reduced_force_vector(Eigen::SparseMatrix<double>& globalStiffnessMatrix, Eigen::VectorXd& globalForceVector, std::vector<int>& freeDofsList, std::map<int, double>& constrainedDegreesOfFreedom)
{
    int totalDofs = globalStiffnessMatrix.rows();
    std::vector<int> freeGlobalValues(static_cast<std::size_t>(totalDofs), -1);

    for (std::size_t i = 0; i < freeDofsList.size(); ++i) 
    {
        const int dof = freeDofsList[i];
        freeGlobalValues[dof] = static_cast<int>(i);
    }

    Eigen::VectorXd reducedForce(static_cast<Eigen::Index>(freeDofsList.size()));

    for (std::size_t i = 0; i < freeDofsList.size(); ++i) 
    {
        reducedForce[static_cast<Eigen::Index>(i)] = globalForceVector[freeDofsList[i]];
    }

    for (int outer = 0; outer < globalStiffnessMatrix.outerSize(); ++outer) {
        for (Eigen::SparseMatrix<double>::InnerIterator entry(globalStiffnessMatrix, outer); entry; ++entry)
        {
            const int reducedRow = freeGlobalValues[entry.row()];
            if (reducedRow < 0) {
                continue; 
            }
            const auto constrained = constrainedDegreesOfFreedom.find(static_cast<int>(entry.col()));

            if (constrained != constrainedDegreesOfFreedom.end()) {
                reducedForce[reducedRow] -= entry.value() * constrained->second;
            }
        }
    }
    return reducedForce;
}

Eigen::VectorXd StructuralSolverHelpers::solve_for_free_displacements(Eigen::SparseMatrix<double> freeStiffnessMatrix, Eigen::VectorXd reducedForce)
{
    if (freeStiffnessMatrix.rows() != freeStiffnessMatrix.cols()) {
        throw std::invalid_argument("Free stiffness matrix must be square");
    }
    if (freeStiffnessMatrix.cols() != reducedForce.size())
    {
        throw std::invalid_argument("Number of columns in Free Stiffness Matrix and Reduced Force Vector do not match!");
    }
    if (freeStiffnessMatrix.rows() == 0) {
        return Eigen::VectorXd(0);
    }
    Eigen::SimplicialLDLT<Eigen::SparseMatrix<double>> solver;
    solver.compute(freeStiffnessMatrix);
    if (solver.info() != Eigen::Success) {
        throw std::runtime_error("Failed to factorize Free Stiffness Matrix");
    }
    Eigen::VectorXd freeDisplacements = solver.solve(reducedForce);
    const auto& pivots = solver.vectorD();
    const double scale = pivots.cwiseAbs().maxCoeff();
    const double pivotTolerance = std::numeric_limits<double>::epsilon() * scale * pivots.size();
    if (!pivots.allFinite() || pivots.minCoeff() <= pivotTolerance) {
        throw std::runtime_error("Free stiffness matrix is singular or not positive definite");
    }
    if (solver.info() != Eigen::Success || !freeDisplacements.allFinite()) {
        throw std::runtime_error("Failed to solve for free displacements");
    }
    return freeDisplacements;
}

Eigen::VectorXd StructuralSolverHelpers::create_full_displacement_vector(Eigen::SparseMatrix<double>& globalStiffnessMatrix, std::vector<int>& freeDofs, Eigen::VectorXd& freeDisplacements, std::map<int, double>& constrainedDofs)
{
    auto totalDofs = globalStiffnessMatrix.rows();
    if (freeDofs.size() != freeDisplacements.size())
    {
        throw std::invalid_argument("Free Degrees of Freedom and Free Displacement Vector are not the same size!");
    }
    if (freeDofs.size() + constrainedDofs.size() != totalDofs) {
        throw std::invalid_argument("Free and Constrained Degrees of Freedom to not sum to total number of Degrees of Freedom");
    }
    Eigen::VectorXd displacements = Eigen::VectorXd::Zero(globalStiffnessMatrix.rows());
    for (const auto& [dof, value] : constrainedDofs) {
        if (dof >= totalDofs || dof < 0)
        {
            throw std::out_of_range("Cosntrained Degree of Freedom out of stiffness Matrix");
        }
        displacements[dof] = value;
    }
    for (std::size_t i = 0; i < freeDofs.size(); ++i) {
        if (freeDofs[i] >= totalDofs || freeDofs[i] < 0)
        {
            throw std::out_of_range("Free Degree of Freedom out of stiffness Matrix");
        }
        if (displacements[freeDofs[i]] != 0)
        {
            throw std::invalid_argument("Overlapping Constrained and Free Degrees of Freedom");
        }
        displacements[freeDofs[i]] = freeDisplacements[static_cast<Eigen::Index>(i)];
    }
    return displacements;
}

Eigen::Matrix<double, 6, 1> StructuralSolverHelpers::compute_element_strain(Tetrahedron& tet, Eigen::Matrix<double, 12, 1>& elementDisplacements)
{
    Eigen::Matrix<double, 6, 12> strainDisplacementMatrix = compute_strain_displacement_matrix(tet);
    return strainDisplacementMatrix * elementDisplacements;
}

Eigen::Matrix<double, 6, 1> StructuralSolverHelpers::compute_element_stress(Tetrahedron& tet, Eigen::Matrix<double, 12, 1>& elementDisplacements, IsotropicMaterial& material)
{
    Eigen::Matrix<double, 6, 6> constitutiveMatrix = material.calculate_constitutive_matrix();
    Eigen::Matrix<double, 6, 1> elementStrain = compute_element_strain(tet, elementDisplacements);
    return constitutiveMatrix * elementStrain;
}

Eigen::VectorXd StructuralSolverHelpers::create_reaction_force_vector(Eigen::SparseMatrix<double>& globalStiffness, Eigen::VectorXd& displacements, Eigen::VectorXd& globalForce, std::map<int, double>& constrainedDofs)
{
    if (displacements.size() != globalForce.size()) 
    {
        throw std::invalid_argument("Displacement and Global Force Vectors do not have the same size!");
    }
    Eigen::VectorXd residual = globalStiffness * displacements - globalForce;
    Eigen::VectorXd reactions = Eigen::VectorXd::Zero(globalStiffness.rows());
    for (const auto& [dof, prescribedValue] : constrainedDofs) {
        if (dof >= globalStiffness.rows())
        {
            throw std::out_of_range("Degree of Freedom exceeds total Degrees of Freedom of system!");
        }
        reactions[dof] = residual[dof];
    }
    return reactions;
}
