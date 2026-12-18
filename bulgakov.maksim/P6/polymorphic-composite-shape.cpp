#include "polymorphic-composite-shape.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  PolymorphicCompositeShape::PolymorphicCompositeShape(const CompositeShape &other):
  CompositeShape(other)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(CompositeShape &&other) noexcept:
  CompositeShape(std::move(other))
  {}

  double PolymorphicCompositeShape::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size(); ++i)
    {
      total += get(i).getArea();
    }
    return total;
  }

  rectangle_t PolymorphicCompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("Cannot compute frame rectangle of an empty PolymorphicCompositeShape");
    }

    const rectangle_t firstFrame = get(0).getFrameRect();
    double left = firstFrame.pos.x - firstFrame.width / 2.0;
    double right = firstFrame.pos.x + firstFrame.width / 2.0;
    double bottom = firstFrame.pos.y - firstFrame.height / 2.0;
    double top = firstFrame.pos.y + firstFrame.height / 2.0;

    for (std::size_t i = 1; i < size(); ++i)
    {
      const rectangle_t frame = get(i).getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2.0);
      right = std::max(right, frame.pos.x + frame.width / 2.0);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2.0);
      top = std::max(top, frame.pos.y + frame.height / 2.0);
    }

    return rectangle_t{
      right - left,
      top - bottom,
      point_t{(left + right) / 2.0, (bottom + top) / 2.0}
    };
  }

  void PolymorphicCompositeShape::move(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Target position must be finite");
    }
    if (empty())
    {
      return;
    }
    const point_t center = getFrameRect().pos;
    move(point.x - center.x, point.y - center.y);
  }

  void PolymorphicCompositeShape::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Offset must be finite");
    }
    for (std::size_t i = 0; i < size(); ++i)
    {
      get(i).move(dx, dy);
    }
  }

  void PolymorphicCompositeShape::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive and finite");
    }
    if (empty())
    {
      return;
    }

    const point_t pivot = getFrameRect().pos;
    for (std::size_t i = 0; i < size(); ++i)
    {
      Shape &shape = get(i);
      const point_t before = shape.getFrameRect().pos;
      const point_t target{
        pivot.x + coefficient * (before.x - pivot.x),
        pivot.y + coefficient * (before.y - pivot.y)
      };

      shape.scale(coefficient);

      const point_t after = shape.getFrameRect().pos;
      shape.move(target.x - after.x, target.y - after.y);
    }
  }

  Shape *PolymorphicCompositeShape::clone() const
  {
    return new PolymorphicCompositeShape(*this);
  }
}
