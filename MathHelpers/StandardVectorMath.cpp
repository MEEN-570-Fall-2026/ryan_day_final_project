#include "StandardVectorMath.hpp"

std::vector<double> StandardVectorMath::multiply_vector_by_scalar(std::vector<double> vector, double scalar)
{
    for (int i = 0; i < vector.size(); i++)
    {
        vector[i] = vector[i] * scalar;
    }
    return vector;
}