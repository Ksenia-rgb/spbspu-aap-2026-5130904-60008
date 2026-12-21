#include "composite-shape.hpp"
#include <geometry.hpp>
#include <cmath>
#include <stdexcept>

namespace vitvickij
{
  double CompositeShape::getArea() const
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size(); ++i)
    {
      area += get(i).getArea();
    }
    return area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    return frameOf(
        [this](std::size_t i) -> const Shape&
        {
          return get(i);
        },
        size());
  }

  void CompositeShape::move(const point_t& point)
  {
    const point_t center = getFrameRect().pos;
    move(point.x - center.x, point.y - center.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size(); ++i)
    {
      get(i).move(dx, dy);
    }
  }

  void CompositeShape::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive and finite");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size(); ++i)
    {
      scaleAroundPoint(get(i), center, factor);
    }
  }
}
