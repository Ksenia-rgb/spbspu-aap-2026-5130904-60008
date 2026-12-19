#ifndef COMMON_SHAPE_UTILS_HPP
#define COMMON_SHAPE_UTILS_HPP

#include "shape.hpp"

namespace bulgakov {
void requirePositive(double value, const char *message);
void requirePoint(point_t point);
void scaleAbout(Shape &shape, point_t pivot, double coefficient);
} // namespace bulgakov

#endif
