#ifndef SOLVER_SOLUTION
#define SOLVER_SOLUTION

#include "Tetrahedron.hpp"
#include <vector>

class Solution
{
    public:
        Solution(std::vector<Tetrahedron> tets);
        virtual ~Solution() = default;
        std::vector<Tetrahedron> get_tets() const;

    protected:
        std::vector<Tetrahedron> tets;
};

#endif