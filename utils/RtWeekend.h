#ifndef RTWEEKEND_H
#define RTWEEKEND_H
#include <limits>

constexpr double Infinity = std::numeric_limits<double>::infinity();
constexpr double Pi = 3.1415926535897932385;

inline double DegreesToRadius(double degrees)
{
    return degrees * Pi / 180.0;
}

#include "Color.h"
#include "Ray.h"
#include "Vector3.h"
#include "Interval.h"

#endif //RTWEEKEND_H
