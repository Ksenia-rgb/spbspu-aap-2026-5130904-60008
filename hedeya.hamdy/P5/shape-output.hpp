#ifndef SHAPE_OUTPUT_HPP
#define SHAPE_OUTPUT_HPP

#include <cstddef>
#include <iosfwd>

#include "base-types.hpp"
#include "shape.hpp"

namespace hedeya
{
  void printFrameRect(std::ostream& out, const rectangle_t& frame);
  void printShape(std::ostream& out, const Shape& shape);
  void printShapes(std::ostream& out, Shape* const* shapes, std::size_t count);
  double getTotalArea(Shape* const* shapes, std::size_t count);
  rectangle_t getOverallFrameRect(Shape* const* shapes, std::size_t count);
}

#endif
