#ifndef STRUCTURAL_SOLUTION
#define STRUCTURAL_SOLUTION

#include "Solution.hpp"
#include <Eigen/Dense>

class StructuralSolution : public Solution
{
    public:
        StructuralSolution(std::vector<Tetrahedron> tets, std::vector<Eigen::Matrix<double, 6, 1>> strains, std::vector<Eigen::Matrix<double, 6, 1>> stresses, Eigen::VectorXd reactionForces);
        std::vector<Eigen::Matrix<double, 6, 1>> get_strains();
        std::vector<Eigen::Matrix<double, 6, 1>> get_stresses();

    private:
        std::vector<Eigen::Matrix<double, 6, 1>> strains;
        std::vector<Eigen::Matrix<double, 6, 1>> stresses;
        Eigen::Vector3d reactionForces;
};

#endif