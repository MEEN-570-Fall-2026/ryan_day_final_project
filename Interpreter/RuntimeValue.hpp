#ifndef RUNTIMEVALUE
#define RUNTIMEVALUE

#include <memory>
#include <string>
#include <variant>
#include <stdexcept>
#include <vector>

class CADObject; // Forward Declaration for compiler
class ViewerAPI;
class Mesher;
class Mesh;
class StructuralSolver;
class Solution;
class StructuralPointConstraint;
class PointLoad;
class IsotropicMaterial;

class RuntimeValue {
    public:
        using CADObjectPointer = std::shared_ptr<CADObject>;
        using ViewerAPIPointer = std::shared_ptr<ViewerAPI>;
        using MesherPointer = std::shared_ptr<Mesher>;
        using MeshPointer = std::shared_ptr<Mesh>;
        using StructuralSolverPointer = std::shared_ptr<StructuralSolver>;
        using SolutionPointer = std::shared_ptr<Solution>;
        using StructuralPointConstraintPointer = std::shared_ptr<StructuralPointConstraint>;
        using PointLoadPointer = std::shared_ptr<PointLoad>;
        using IsotropicMaterialPointer = std::shared_ptr<IsotropicMaterial>;
        using SolutionsPointers = std::vector<std::shared_ptr<Solution>>;
        using RuntimeVector = std::vector<RuntimeValue>;
        using Storage = std::variant<
            std::monostate,
            int,
            double,
            bool,
            const char*,
            std::string,
            CADObjectPointer,
            ViewerAPIPointer,
            MesherPointer,
            MeshPointer,
            StructuralSolverPointer,
            SolutionPointer,
            StructuralPointConstraintPointer,
            PointLoadPointer,
            IsotropicMaterialPointer,
            SolutionsPointers,
            RuntimeVector
        >;

        RuntimeValue() = default;
        RuntimeValue(int value);
        RuntimeValue(double value);
        RuntimeValue(bool value);
        RuntimeValue(const char* value);
        RuntimeValue(std::string value);
        RuntimeValue(CADObjectPointer value);
        RuntimeValue(ViewerAPIPointer value);
        RuntimeValue(MesherPointer value);
        RuntimeValue(MeshPointer value);
        RuntimeValue(StructuralSolverPointer value);
        RuntimeValue(SolutionPointer value);
        RuntimeValue(StructuralPointConstraintPointer value);
        RuntimeValue(PointLoadPointer value);
        RuntimeValue(IsotropicMaterialPointer value);
        RuntimeValue(SolutionsPointers value);
        RuntimeValue(RuntimeVector value);

        template <typename T>
        bool is() const {
            return std::holds_alternative<T>(value);
        }

        template <typename T>
        T as() const {
            if (const auto* stored = std::get_if<T>(&value)) {
                return *stored;
            }
            throw std::runtime_error("RuntimeValue type mismatch");
        }

        double as_number() const;
    

    private:
        Storage value{};
};

#endif
