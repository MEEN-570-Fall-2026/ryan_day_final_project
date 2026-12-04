#include "gtest/gtest.h"
#include "Point.hpp"
#include "Tetrahedron.hpp"


namespace {
    std::vector<std::shared_ptr<Point>> make_volume_test_vertices(std::initializer_list<Point> points)
    {
        std::vector<std::shared_ptr<Point>> vertices;
        for (const Point& point : points) {
            vertices.push_back(std::make_shared<Point>(point));
        }
        return vertices;
    }
}

TEST(Tetrahedron, GivenAUnitTetrahedron_WhenComputingVolume_ExpectOneSixth)
{
    std::vector<std::shared_ptr<Point>> vertices = make_volume_test_vertices({
        Point{0, 0, 0},
        Point{1, 0, 0},
        Point{0, 1, 0},
        Point{0, 0, 1}
    });
    Tetrahedron tet{vertices};
    EXPECT_NEAR(tet.get_volume(), 1.0 / 6.0, 1e-12);
}