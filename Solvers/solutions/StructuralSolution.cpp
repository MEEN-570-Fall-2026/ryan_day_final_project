#include "StructuralSolution.hpp"

StructuralSolution::StructuralSolution(std::vector<Tetrahedron> tets, std::vector<Eigen::Matrix<double, 6, 1>> strains, std::vector<Eigen::Matrix<double, 6, 1>> stresses, Eigen::VectorXd reactionForces) :
    Solution{tets},
    strains{strains},
    stresses{stresses},
    reactionForces{reactionForces}
{
}

std::vector<Eigen::Matrix<double, 6, 1>> StructuralSolution::get_strains()
{
    return strains;
}

std::vector<Eigen::Matrix<double, 6, 1>> StructuralSolution::get_stresses()
{
    return stresses;
}
