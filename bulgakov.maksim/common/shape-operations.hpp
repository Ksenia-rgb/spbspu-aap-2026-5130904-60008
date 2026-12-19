#ifndef SHAPE_OPERATIONS_HPP
#define SHAPE_OPERATIONS_HPP

#include "shape.hpp"

namespace bulgakov {
void requirePositive(double value, const char *message);
void requirePoint(point_t point);
void scaleAbout(Shape &shape, point_t pivot, double coefficient);
} // namespace bulgakov

#endif
