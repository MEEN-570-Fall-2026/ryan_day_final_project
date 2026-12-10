#ifndef INTERPRETERFECAD
#define INTERPRETERFECAD

#include "ParseTree.hpp"
#include <map>
#include <string>
#include "primitives3d/Object3d.hpp"
#include "Context.hpp"
#include "ObjectFactory.hpp"

class Interpreter {
    public:
        Interpreter(Context* context);
        void interpret_trees(const std::vector<ParseTree>& trees);
        void interpret(const ParseTree& tree);

    private:
        std::map<std::string, Object3d*> objects3dVariableMap;
        ParseNode* find_deepest_leaf(std::map<ParseNode*, int> leafMap);
        RuntimeValue evaluate_node(ParseNode* node);
        RuntimeValue evaluate_start_node(ParseNode* node);
        RuntimeValue evaluate_object_node(ParseNode* node);
        RuntimeValue evaluate_argument_node(ParseNode* node);
        RuntimeValue evaluate_variable_node(ParseNode* node);
        RuntimeValue evaluate_member_method_node(ParseNode* node);
        RuntimeValue evaluate_vector_node(ParseNode* node);
        RuntimeValue evaluate_index_node(ParseNode* node);
        RuntimeValue find_cad_object_invoke(std::shared_ptr<CADObject> CadObject, std::string method, std::vector<RuntimeValue> args);
        Context* context{nullptr};


        ObjectFactory factory;
};

#endif
