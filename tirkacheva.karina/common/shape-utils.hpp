#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace tirkacheva
{
  void scaleFromPoint(Shape &, point_t, double);
  void printFrame(const rectangle_t &);
  rectangle_t unionFrame(const rectangle_t &, const rectangle_t &);
}

#endif
