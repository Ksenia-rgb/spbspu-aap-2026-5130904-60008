#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP
#include "shape.hpp"
#include <functional>
#include <cstddef>

namespace vitvickij
{
  using ConstShapeAccess = std::function< const Shape&(std::size_t) >;
  void scaleAroundPoint(Shape& shape, const point_t& point, double factor);
  rectangle_t frameOf(const ConstShapeAccess& shape, std::size_t count);
}
#endif
