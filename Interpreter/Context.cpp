#include "Context.hpp"
#include "ViewerAPI.hpp"
#include <iostream>
#include "ContextException.hpp"

Context::Context(std::shared_ptr<ViewerAPI> viewerSharedPointer)
{
    variableMap["Viewer"] = RuntimeValue(viewerSharedPointer);
}

Context::Context(std::shared_ptr<ViewerAPI> viewerSharedPointer, std::shared_ptr<Mesher> mesherSharedPointer)
{
    variableMap["Viewer"] = RuntimeValue(viewerSharedPointer);
    variableMap["Mesher"] = RuntimeValue(mesherSharedPointer);
}

Context::Context(std::shared_ptr<ViewerAPI> viewerSharedPointer, std::shared_ptr<Mesher> mesherSharedPointer, std::shared_ptr<StructuralSolver> structuralSolverSharedPointer)
{
    variableMap["Viewer"] = RuntimeValue(viewerSharedPointer);
    variableMap["Mesher"] = RuntimeValue(mesherSharedPointer);
    variableMap["StructuralSolver"] = RuntimeValue(structuralSolverSharedPointer);
}

void Context::add(std::string variableName, RuntimeValue value)
{
    variableMap[variableName] = value;
}

RuntimeValue Context::get(std::string variableName)
{
    if (variableName == "null")
    {
        return RuntimeValue{"null"};
    }
    try {
        std::cout << "Getting: " << variableName << std::endl;
        return variableMap.at(variableName);
    }
    catch (std::out_of_range) {
        throw ContextException(variableName);
    }
}
