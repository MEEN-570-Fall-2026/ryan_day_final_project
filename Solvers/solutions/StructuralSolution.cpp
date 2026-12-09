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

void StructuralSolution::set_deformation_scale(double value)
{
    deformationScale = value;
}

double StructuralSolution::get_deformation_scale() const
{
    return deformationScale;
}

StructuralSolution::SolutionDisplayType StructuralSolution::get_display_type() const
{
    return currentResultDisplay;
}

void StructuralSolution::display_stress_xx()
{
    currentResultDisplay = SolutionDisplayType::STRESS_XX;
}

void StructuralSolution::display_stress_yy()
{
    currentResultDisplay = SolutionDisplayType::STRESS_YY;
}

void StructuralSolution::display_stress_zz()
{
    currentResultDisplay = SolutionDisplayType::STRESS_ZZ;
}

void StructuralSolution::display_max_principal_stress()
{
    currentResultDisplay = SolutionDisplayType::MAX_PRINCIPAL;
}

RuntimeValue StructuralSolution::invoke(const std::string& method, const std::vector<RuntimeValue>& args)
{
    if (method == "set_deformation_scale" && args.size() == 1)
    {
        double value = args[0].as_number();
        set_deformation_scale(value);
        return RuntimeValue{};
    }
    else if (method == "get_deformation_scale" && args.size() == 0)
    {
        return RuntimeValue{get_deformation_scale()};
    }
    else if (method == "display_stress_xx" && args.size() == 0)
    {
        display_stress_xx();
        return RuntimeValue{};
    }
    else if (method == "display_stress_yy" && args.size() == 0)
    {
        display_stress_yy();
        return RuntimeValue{};
    }
    else if (method == "display_stress_zz" && args.size() == 0)
    {
        display_stress_zz();
        return RuntimeValue{};
    }
    else if (method == "display_max_principal_stress" && args.size() == 0)
    {
        display_max_principal_stress();
        return RuntimeValue{};
    }
    throw std::runtime_error("Unknown method " + method + " with supplied arguments!");
}
