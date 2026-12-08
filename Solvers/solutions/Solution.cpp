#include "Solution.hpp"

Solution::Solution(std::vector<Tetrahedron> tets) : tets{tets}
{
}

std::vector<Tetrahedron> Solution::get_tets() const
{
    return tets;
}
