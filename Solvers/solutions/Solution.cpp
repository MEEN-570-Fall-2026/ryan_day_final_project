#include "Solution.hpp"

Solution::Solution(std::vector<Tetrahedron> tets, std::shared_ptr<Mesh> mesh) : tets{tets}, mesh{mesh}
{
}

std::vector<Tetrahedron> Solution::get_tets() const
{
    return tets;
}

std::shared_ptr<Mesh> Solution::get_mesh() const
{
    return mesh;
}
