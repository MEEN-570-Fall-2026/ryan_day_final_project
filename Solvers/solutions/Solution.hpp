#ifndef SOLVER_SOLUTION
#define SOLVER_SOLUTION

#include "Tetrahedron.hpp"
#include <vector>
#include "CADObject.hpp"

class Solution
{
    public:
        Solution(std::vector<Tetrahedron> tets, std::shared_ptr<Mesh> mesh);
        virtual ~Solution() = default;
        std::vector<Tetrahedron> get_tets() const;
        std::shared_ptr<Mesh> get_mesh() const;

    protected:
        std::vector<Tetrahedron> tets;
        std::shared_ptr<Mesh> mesh;
};

#endif