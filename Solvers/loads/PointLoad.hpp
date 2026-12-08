#ifndef POINTLOAD
#define POINTLOAD

#include "Point.hpp"
#include <vector>
#include "CADObject.hpp"

class PointLoad : public CADObject {
    public:
        PointLoad(Point point, double xLoad, double yLoad, double zLoad);

        Point get_load_location();
        std::vector<double> get_load_vector();

        double get_x_load();
        double get_y_load();
        double get_z_load();

        RuntimeValue invoke(const std::string& method, const std::vector<RuntimeValue>& args);

    private:
        Point loadLocation;
        std::vector<double> loadVector;

};

#endif