#ifndef ISOTROPICMATERIAL
#define ISOTROPICMATERIAL

#include <optional>
#include <Eigen/Dense>
#include "CADObject.hpp"

class IsotropicMaterial : public CADObject {
    public:
        IsotropicMaterial() = default;
        
        void set_poissons_ratio(double value);
        void set_modulus_of_elasticity(double value);
        

        double get_poissons_ratio();
        double get_modulus_of_elasticity();
        Eigen::Matrix<double, 6, 6> calculate_constitutive_matrix() const;

        RuntimeValue invoke(const std::string& method, const std::vector<RuntimeValue>& args);

    private:
        std::optional<double> poissonsRatio = std::nullopt;
        std::optional<double> modulusOfElasticity = std::nullopt;



};


#endif