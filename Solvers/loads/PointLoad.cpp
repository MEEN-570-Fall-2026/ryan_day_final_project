#include "loads/PointLoad.hpp"

PointLoad::PointLoad(Point point, double xLoad, double yLoad, double zLoad) : 
    loadLocation{point},
    loadVector{xLoad, yLoad, zLoad}
{
}

Point PointLoad::get_load_location()
{
    return loadLocation;
}

std::vector<double> PointLoad::get_load_vector()
{
    return loadVector;
}
