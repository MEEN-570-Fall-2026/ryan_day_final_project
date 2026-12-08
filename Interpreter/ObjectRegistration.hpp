#ifndef OBJECTREGISTRATION
#define OBJECTREGISTRATION

#include "RuntimeValue.hpp"
#include <vector>
#include "loads/PointLoad.hpp"
#include "constraints/structural/StructuralPointConstraint.hpp"

class ObjectFactory;

void register_objects(ObjectFactory& factory);
RuntimeValue::CADObjectPointer create_point(const std::vector<RuntimeValue>& args);
RuntimeValue::CADObjectPointer create_cube(const std::vector<RuntimeValue>& args);
RuntimeValue::CADObjectPointer create_point_load(const std::vector<RuntimeValue>& args);
RuntimeValue::CADObjectPointer create_structural_point_constraint(const std::vector<RuntimeValue>& args);
RuntimeValue::CADObjectPointer create_isotropic_material(const std::vector<RuntimeValue>& args);


#endif