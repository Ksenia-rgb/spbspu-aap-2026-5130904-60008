#ifndef SHAPE_TRANSFORM_HPP
#define SHAPE_TRANSFORM_HPP

#include <cstddef>

#include "base-types.hpp"
#include "shape.hpp"

namespace hedeya
{
  void scaleShape(Shape& shape, const point_t& center, double factor);
  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& center, double factor);
}

#endif
