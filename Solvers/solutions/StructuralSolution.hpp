#ifndef STRUCTURAL_SOLUTION
#define STRUCTURAL_SOLUTION

#include "Solution.hpp"
#include <Eigen/Dense>

class StructuralSolution : public Solution
{
    public:
        StructuralSolution(std::vector<Tetrahedron> tets, std::shared_ptr<Mesh> mesh, std::vector<Eigen::Matrix<double, 6, 1>> strains, std::vector<Eigen::Matrix<double, 6, 1>> stresses, Eigen::VectorXd reactionForces, Eigen::VectorXd displacements);
        std::vector<Eigen::Matrix<double, 6, 1>> get_strains() const;
        std::vector<Eigen::Matrix<double, 6, 1>> get_stresses() const;
        Eigen::VectorXd get_reaction_forces() const;
        Eigen::VectorXd get_displacements() const;
        void set_deformation_scale(double value);
        double get_deformation_scale() const;


        RuntimeValue invoke(const std::string& method, const std::vector<RuntimeValue>& args);

    private:
        std::vector<Eigen::Matrix<double, 6, 1>> strains;
        std::vector<Eigen::Matrix<double, 6, 1>> stresses;
        Eigen::VectorXd reactionForces;
        Eigen::VectorXd displacements;
        double deformationScale = 1.0;
};

#endif