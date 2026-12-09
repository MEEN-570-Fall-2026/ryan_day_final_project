#ifndef STRUCTURAL_SOLUTION
#define STRUCTURAL_SOLUTION

#include "Solution.hpp"
#include <Eigen/Dense>

class StructuralSolution : public Solution
{
    public:
        enum class SolutionDisplayType {
            STRESS_XX,
            STRESS_YY,
            STRESS_ZZ,
            SHEAR_STRESS_XY,
            SHEAR_STRESS_YZ,
            SHEAR_STRESS_ZX,
            STRAIN_XX,
            STRAIN_YY,
            STRAIN_ZZ,
            SHEAR_STRAIN_XY,
            SHEAR_STRAIN_YZ,
            SHEAR_STRAIN_ZX,
            MAX_PRINCIPAL,
            MIN_PRINCIPAL,
            VON_MISES,
            REACTION_FORCES,
            DISPLACEMENT_MAGNITUDE
        };

        StructuralSolution(std::vector<Tetrahedron> tets, std::shared_ptr<Mesh> mesh, std::vector<Eigen::Matrix<double, 6, 1>> strains, std::vector<Eigen::Matrix<double, 6, 1>> stresses, Eigen::VectorXd reactionForces, Eigen::VectorXd displacements);
        std::vector<Eigen::Matrix<double, 6, 1>> get_strains() const;
        std::vector<Eigen::Matrix<double, 6, 1>> get_stresses() const;
        Eigen::VectorXd get_reaction_forces() const;
        Eigen::VectorXd get_displacements() const;
        void set_deformation_scale(double value);
        double get_deformation_scale() const;

        SolutionDisplayType get_display_type() const;

        void display_stress_xx();
        void display_stress_yy();
        void display_stress_zz();
        void display_max_principal_stress();


        RuntimeValue invoke(const std::string& method, const std::vector<RuntimeValue>& args);

    private:
        std::vector<Eigen::Matrix<double, 6, 1>> strains;
        std::vector<Eigen::Matrix<double, 6, 1>> stresses;
        Eigen::VectorXd reactionForces;
        Eigen::VectorXd displacements;
        double deformationScale = 1.0;

        SolutionDisplayType currentResultDisplay = SolutionDisplayType::DISPLACEMENT_MAGNITUDE;
};

#endif