#ifndef SHAPE_TRANSFORM_CPP
#define SHAPE_TRANSFORM_CPP

#include "shape-transform.hpp"

#include <cstddef>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace hedeya
{
  namespace
  {
    constexpr double ORIGIN_X = 0.0;
    constexpr double ORIGIN_Y = 0.0;
  }
}

void hedeya::scaleShape(Shape& shape, const point_t& center, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }

  const rectangle_t original_frame = shape.getFrameRect();
  shape.move(point_t{ORIGIN_X, ORIGIN_Y});
  const rectangle_t moved_frame = shape.getFrameRect();
  const point_t shape_center{original_frame.pos.x - moved_frame.pos.x, original_frame.pos.y - moved_frame.pos.y};
  const point_t new_center{
      center.x + (shape_center.x - center.x) * factor, center.y + (shape_center.y - center.y) * factor};
  shape.move(new_center);
  shape.scale(factor);
}

void hedeya::scaleShapes(Shape* const* shapes, std::size_t count, const point_t& center, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    scaleShape(*shapes[i], center, factor);
  }
}

#endif
