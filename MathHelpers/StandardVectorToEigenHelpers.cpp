#include "StandardVectorToEigenHelpers.hpp"

Eigen::Vector3d StandardVectorToEigenHelpers::point_to_eigen(Point & point)
{
    return Eigen::Vector3d(point.x(), point.y(), point.z());
}