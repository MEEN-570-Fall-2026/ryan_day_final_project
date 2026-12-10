#ifndef PARSETREE
#define PARSETREE

#include "ParseNode.hpp"
#include <vector>
#include <map>
#include <string>
#include <memory>

class ParseTree {
public:
    ParseTree(ParseNode* headNode);
    ParseTree(const ParseTree&) = delete;
    ParseTree& operator=(const ParseTree&) = delete;
    ParseTree(ParseTree&&) noexcept = default;
    ParseTree& operator=(ParseTree&&) noexcept = default;
    ParseNode* get_head_node() const;
    std::map<ParseNode*, int> get_leaf_nodes();

    bool operator==(const ParseTree& other) const;
    bool operator!=(const ParseTree& other) const;

    std::string to_string() const;
    
    void PrintTo(const ParseTree& tree, std::ostream* os);

private:
    std::unique_ptr<ParseNode> headNode;
    std::map<ParseNode*, int> leafNodes;
    
    void update_leaf_nodes();
    void find_new_leaves(ParseNode*, int startingDepth);

    void append_node_string(std::ostringstream& out,
        ParseNode* node,
        const std::string& prefix,
        bool is_last,
        bool is_root) const;
    

};


#endif
