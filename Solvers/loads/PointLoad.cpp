#include "loads/PointLoad.hpp"
#include <memory>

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

double PointLoad::get_x_load()
{
    return loadVector[0];
}

double PointLoad::get_y_load()
{
    return loadVector[1];
}

double PointLoad::get_z_load()
{
    return loadVector[2];
}

RuntimeValue PointLoad::invoke(const std::string& method, const std::vector<RuntimeValue>& args)
{
    if (method == "get_load_location" && args.size() == 0)
    {
        std::shared_ptr<Point> point = std::make_shared<Point>(get_load_location());
        return RuntimeValue{point};
    }
    else if (method == "get_x_load" && args.size() == 0)
    {
        return RuntimeValue{get_x_load()};
    }
    else if (method == "get_y_load" && args.size() == 0)
    {
        return RuntimeValue{get_y_load()};
    }
    else if (method == "get_z_load" && args.size() == 0)
    {
        return RuntimeValue{get_z_load()};
    }
    throw std::runtime_error("Unknown method " + method + " with supplied arguments!");
}
