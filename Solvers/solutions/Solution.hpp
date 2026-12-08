#ifndef SOLVER_SOLUTION
#define SOLVER_SOLUTION

#include "Tetrahedron.hpp"
#include <vector>

class Solution
{
    public:
        Solution(std::vector<Tetrahedron> tets);
        std::vector<Tetrahedron> get_tets();

    protected:
        std::vector<Tetrahedron> tets;
};

#endif