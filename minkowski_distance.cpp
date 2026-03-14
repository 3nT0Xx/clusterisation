#include "minkowski_distance.h"

#include <cmath>
double distance(double x_1, double y_1, double x_2, double y_2) {
    double result = 0;
    double p_coeff = 3;
    result = pow((pow(abs(x_1 - x_2), p_coeff) + pow(abs(y_1 - y_2), p_coeff)),1.0/p_coeff);
    return result;
}
