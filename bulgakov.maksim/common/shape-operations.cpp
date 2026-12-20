#include "shape-operations.hpp"
#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  void requirePositive(double value, const char *message)
  {
    if (!std::isfinite(value) || value <= 0.0)
    {
      throw std::invalid_argument(message);
    }
  }

  void requirePoint(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
  }

  void scaleAbout(Shape &shape, point_t pivot, double coefficient)
  {
    requirePoint(pivot);
    requirePositive(coefficient, "Scale coefficient must be positive and finite");

    const point_t before = shape.getFrameRect().pos;
    requirePoint(before);
    const point_t target{pivot.x + coefficient * (before.x - pivot.x), pivot.y + coefficient * (before.y - pivot.y)};
    requirePoint(target);

    const point_t offset{target.x - before.x, target.y - before.y};
    requirePoint(offset);

    shape.scale(coefficient);
    shape.move(offset.x, offset.y);
  }
}
