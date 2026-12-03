#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "shape.hpp"
#include <cstddef>

namespace bakoz
{
  namespace detail
  {
    void requirePositive(double value, const char *message);
    void requirePoint(point_t point);
  }

  rectangle_t getTotalFrame(const Shape *const shapes[], std::size_t count);
  void scaleAbout(Shape &shape, point_t pivot, double k);
  void scaleAll(Shape *shapes[], std::size_t count, point_t pivot, double k);
  void printFrame(rectangle_t frame);
  void printShapes(const Shape *const shapes[], std::size_t count);
}

#endif
