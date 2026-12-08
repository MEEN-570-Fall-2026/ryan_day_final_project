#include "ObjectRegistration.hpp"
#include "ObjectFactory.hpp"
#include "Point.hpp"
#include "primitives3d/Cube.hpp"
#include "materials/IsotropicMaterial.hpp"
#include <vector>
#include <optional>

void register_objects(ObjectFactory& factory)
{
    factory.register_type("Point", create_point);
    factory.register_type("Cube", create_cube);
    factory.register_type("PointLoad", create_point_load);
    factory.register_type("StructuralPointConstraint", create_structural_point_constraint);
    factory.register_type("IsotropicMaterial", create_isotropic_material);
}


RuntimeValue::CADObjectPointer create_point(const std::vector<RuntimeValue>& args)
{
    if (args.size() == 3) {
        return std::make_shared<Point>(
            args[0].as_number(),
            args[1].as_number(),
            args[2].as_number()
        );
    }
}

RuntimeValue::CADObjectPointer create_cube(const std::vector<RuntimeValue>& args)
{
    if (args.size() == 3) {
        return std::make_shared<Cube>(
            args[0].as_number(),
            args[1].as_number(),
            args[2].as_number()
        );
    }
    else if (args.size() == 4) {
        auto retrievedObject = args[0].as<RuntimeValue::CADObjectPointer>();
        auto pointArgument = std::dynamic_pointer_cast<Point>(retrievedObject);
        return std::make_shared<Cube>(
            *pointArgument,
            args[1].as_number(),
            args[2].as_number(),
            args[3].as_number()
        );
    }
}

RuntimeValue::CADObjectPointer create_point_load(const std::vector<RuntimeValue> &args)
{
    if (args.size() == 4) 
    {
        auto retrievedObject = args[0].as<RuntimeValue::CADObjectPointer>();
        auto pointArgument = std::dynamic_pointer_cast<Point>(retrievedObject);
        return std::make_shared<PointLoad>(
            *pointArgument,
            args[1].as_number(),
            args[2].as_number(),
            args[3].as_number()
        );
    }
}

RuntimeValue::CADObjectPointer create_structural_point_constraint(const std::vector<RuntimeValue> &args)
{
    if (args.size() == 4) 
    {
        auto retrievedObject = args[0].as<RuntimeValue::CADObjectPointer>();
        auto pointArgument = std::dynamic_pointer_cast<Point>(retrievedObject);
        std::vector<std::optional<double>> constraints;
        for (int i = 1; i < 4; i++) 
        {
            if (args[i].is<std::string>() && args[i].as<std::string>() == "null") 
            {
                constraints.push_back(std::nullopt);
            } 
            else 
            {
                constraints.push_back(args[i].as_number());
            }
        }
        return std::make_shared<StructuralPointConstraint>(
            *pointArgument,
            constraints[0],
            constraints[1],
            constraints[2]
        );
    }
}

RuntimeValue::CADObjectPointer create_isotropic_material(const std::vector<RuntimeValue> &args)
{
    if (args.size() == 0)
    {
        return std::make_shared<IsotropicMaterial>();
    }
}
