#include "StructuralSolution.hpp"

StructuralSolution::StructuralSolution(std::vector<Tetrahedron> tets, std::shared_ptr<Mesh> mesh, std::vector<Eigen::Matrix<double, 6, 1>> strains, std::vector<Eigen::Matrix<double, 6, 1>> stresses, Eigen::VectorXd reactionForces, Eigen::VectorXd displacements) :
    Solution{tets, mesh},
    strains{strains},
    stresses{stresses},
    reactionForces{reactionForces},
    displacements{displacements}
{
}

std::vector<Eigen::Matrix<double, 6, 1>> StructuralSolution::get_strains() const
{
    return strains;
}

std::vector<Eigen::Matrix<double, 6, 1>> StructuralSolution::get_stresses() const
{
    return stresses;
}

Eigen::VectorXd StructuralSolution::get_reaction_forces() const
{
    return reactionForces;
}

Eigen::VectorXd StructuralSolution::get_displacements() const
{
    return displacements;
}

RuntimeValue StructuralSolution::invoke(const std::string &method, const std::vector<RuntimeValue> &args)
{
    return RuntimeValue();
}
