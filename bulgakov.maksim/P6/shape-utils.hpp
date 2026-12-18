#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <iosfwd>
#include "base-types.hpp"
#include "composite-shape.hpp"
#include "shape.hpp"

namespace bulgakov
{
  rectangle_t getTotalFrame(const CompositeShape &shapes);
  void scaleAbout(Shape &shape, point_t pivot, double k);
  void scaleAll(CompositeShape &shapes, point_t pivot, double k);
  void printFrame(std::ostream &out, rectangle_t frame);
  void printShapes(std::ostream &out, const CompositeShape &shapes);
}

#endif
