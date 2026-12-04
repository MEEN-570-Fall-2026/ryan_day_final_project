#include "gtest/gtest.h"
#include "Point.hpp"
#include "Tetrahedron.hpp"
#include <memory>
#include <initializer_list>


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

TEST(Tetrahedron, GivenATranslatedAndScaledTetrahedron_WhenComputingVolume_ExpectCorrectVolume)
{
    Tetrahedron tet{make_volume_test_vertices({
        Point{2, -3, 5},
        Point{4, -3, 5},
        Point{2,  0, 5},
        Point{2, -3, 9}
    })};

    EXPECT_NEAR(tet.get_volume(), 4.0, 1e-12);
}

TEST(Tetrahedron, GivenATetrahedronWithSwappedVertices_WhenComputingVolume_ExpectSameVolume)
{
    auto vertices = make_volume_test_vertices({
        Point{0, 0, 0},
        Point{1, 0, 0},
        Point{1, 1, 0},
        Point{1, 1, 1}
    });

    Tetrahedron original{vertices};

    std::swap(vertices[0], vertices[1]);
    Tetrahedron reordered{vertices};

    EXPECT_NEAR(original.get_volume(), 1.0 / 6.0, 1e-12);
    EXPECT_NEAR(reordered.get_volume(), original.get_volume(), 1e-12);
}

TEST(Tetrahedron, GivenACoplanarTetrahedron_WhenComputingVolume_ExpectZero)
{
    Tetrahedron tet{make_volume_test_vertices({
        Point{0, 0, 0},
        Point{1, 0, 0},
        Point{0, 1, 0},
        Point{1, 1, 0}
    })};

    EXPECT_NEAR(tet.get_volume(), 0.0, 1e-12);
}

TEST(Tetrahedron, GivenASkewedTetrahedron_WhenComputingVolume_ExpectCorrectVolume)
{
    Tetrahedron tet{make_volume_test_vertices({
        Point{0, 0, 0},
        Point{1, 0, 1},
        Point{0, 2, 0},
        Point{1, 1, 3}
    })};

    EXPECT_NEAR(tet.get_volume(), 2.0 / 3.0, 1e-12);
}