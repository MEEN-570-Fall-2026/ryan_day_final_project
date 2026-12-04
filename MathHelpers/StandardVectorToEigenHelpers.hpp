#ifndef STANDARD_VECTOR_TO_EIGEN_HELPERS
#define STANDARD_VECTOR_TO_EIGEN_HELPERS

#include <Eigen/Dense>
#include "Point.hpp"

namespace StandardVectorToEigenHelpers {
    Eigen::Vector3d point_to_eigen(Point& point);
}

#endif