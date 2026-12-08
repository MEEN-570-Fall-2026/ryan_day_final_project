#include "StructuralPointConstraint.hpp"
#include "UnassignedConstraintException.hpp"

StructuralPointConstraint::StructuralPointConstraint(Point point, std::optional<double> xDisplacement, std::optional<double> yDisplacement, std::optional<double> zDisplacement) : 
    PointConstraint{point},
    xDisplacement{xDisplacement},
    yDisplacement{yDisplacement},
    zDisplacement{zDisplacement}
{
}

double StructuralPointConstraint::get_x_displacement() const
{
    if (!xDisplacement.has_value())
    {
        throw UnassignedConstraintException("No x displacement assigned for given constraint!");
    }
    return *xDisplacement;
}

double StructuralPointConstraint::get_y_displacement() const
{
    if (!yDisplacement.has_value())
    {
        throw UnassignedConstraintException("No y displacement assigned for given constraint!");
    }
    return *yDisplacement;
}

double StructuralPointConstraint::get_z_displacement() const
{
    if (!zDisplacement.has_value())
    {
        throw UnassignedConstraintException("No x displacement assigned for given constraint!");
    }
    return *zDisplacement;
}

RuntimeValue StructuralPointConstraint::invoke(const std::string& method, const std::vector<RuntimeValue>& args)
{
    if (method == "get_x_displacement" && args.size() == 0)
    {
        return RuntimeValue{get_x_displacement()};
    }
    else if (method == "get_y_displacement" && args.size() == 0)
    {
        return RuntimeValue{get_y_displacement()};
    }
    else if (method == "get_z_displacement" && args.size() == 0)
    {
        return RuntimeValue{get_z_displacement()};
    }
    throw std::runtime_error("Unknown method " + method + " with supplied arguments!");
}

std::unique_ptr<PointConstraint> StructuralPointConstraint::clone() const
{
    return std::make_unique<StructuralPointConstraint>(*this);
}
