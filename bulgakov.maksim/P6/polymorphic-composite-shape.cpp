#include "polymorphic-composite-shape.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace bulgakov
{
  namespace
  {
    constexpr double kTwo = 2.0;

    void requireFinitePoint(point_t point)
    {
      if (!std::isfinite(point.x) || !std::isfinite(point.y))
      {
        throw std::invalid_argument("Coordinates must be finite");
      }
    }
  }

  PolymorphicCompositeShape::PolymorphicCompositeShape(const CompositeShape &other):
    CompositeShape(other)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(CompositeShape &&other) noexcept:
    CompositeShape(std::move(other))
  {}

  double PolymorphicCompositeShape::getArea() const
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size(); ++i)
    {
      total_area += get(i).getArea();
    }
    return total_area;
  }

  rectangle_t PolymorphicCompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("Cannot calculate a frame rectangle for an empty composite shape");
    }

    const rectangle_t first_frame = get(0).getFrameRect();
    double left = first_frame.pos.x - first_frame.width / kTwo;
    double right = first_frame.pos.x + first_frame.width / kTwo;
    double bottom = first_frame.pos.y - first_frame.height / kTwo;
    double top = first_frame.pos.y + first_frame.height / kTwo;

    for (std::size_t i = 1; i < size(); ++i)
    {
      const rectangle_t frame = get(i).getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / kTwo);
      right = std::max(right, frame.pos.x + frame.width / kTwo);
      bottom = std::min(bottom, frame.pos.y - frame.height / kTwo);
      top = std::max(top, frame.pos.y + frame.height / kTwo);
    }

    return rectangle_t{
      right - left,
      top - bottom,
      point_t{(left + right) / kTwo, (bottom + top) / kTwo}
    };
  }

  void PolymorphicCompositeShape::move(point_t point)
  {
    requireFinitePoint(point);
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
      requireFinitePoint(target);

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
