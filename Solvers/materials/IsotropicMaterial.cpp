#include "IsotropicMaterial.hpp"
#include "UnassignedMaterialException.hpp"

void IsotropicMaterial::set_poissons_ratio(double value)
{
    poissonsRatio = value;
}

void IsotropicMaterial::set_modulus_of_elasticity(double value)
{
    modulusOfElasticity = value;
}

double IsotropicMaterial::get_poissons_ratio()
{
    if (!poissonsRatio.has_value()) {
        throw UnassignedMaterialException("Material is missing Poisson's Ratio!");
    }
    return *poissonsRatio;
}

double IsotropicMaterial::get_modulus_of_elasticity()
{
    if (!modulusOfElasticity.has_value()) {
        throw UnassignedMaterialException("Material is missing Modulus of Elasticity!");
    }
    return *modulusOfElasticity;
}

Eigen::Matrix<double, 6, 6> IsotropicMaterial::calculate_constitutive_matrix() const
{
    if (!modulusOfElasticity.has_value() || !poissonsRatio.has_value()) {
        throw UnassignedMaterialException("Modulus of Elasticity and Poisson's ratio must be set before calculating the Constitutive Matrix!");
    }
    Eigen::Matrix<double, 6, 6> matrix;
    double poissonSubtractionTerm = 1 - *poissonsRatio;
    double poissonDivisionTerm = (1 - 2 * *poissonsRatio) / 2.0;
    matrix <<
        poissonSubtractionTerm, *poissonsRatio, *poissonsRatio, 0, 0, 0,
        *poissonsRatio, poissonSubtractionTerm, *poissonsRatio, 0, 0, 0,
        *poissonsRatio, *poissonsRatio, poissonSubtractionTerm, 0, 0, 0,
        0, 0, 0, poissonDivisionTerm, 0, 0,
        0, 0, 0, 0, poissonDivisionTerm, 0,
        0, 0, 0, 0, 0, poissonDivisionTerm;
    return (*modulusOfElasticity / ((1 + *poissonsRatio) * (1 - 2 * *poissonsRatio))) * matrix;
}
