#include "polymorphic-shape.hpp"

#include <utility>

namespace dumina
{
  PolymorphicCompositeShape::PolymorphicCompositeShape(const CompositeShape& shapes):
    CompositeShape(shapes)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(CompositeShape&& shapes):
    CompositeShape(std::move(shapes))
  {}

  double PolymorphicCompositeShape::getArea() const
  {
    return CompositeShape::getArea();
  }

  rectangle_t PolymorphicCompositeShape::getFrameRect() const
  {
    return CompositeShape::getFrameRect();
  }

  void PolymorphicCompositeShape::move(const point_t& point)
  {
    const point_t center = CompositeShape::getFrameRect().pos;
    CompositeShape::move(point.x - center.x, point.y - center.y);
  }

  void PolymorphicCompositeShape::move(double dx, double dy)
  {
    CompositeShape::move(dx, dy);
  }

  void PolymorphicCompositeShape::scale(double factor)
  {
    scaleAbout(CompositeShape::getFrameRect().pos, factor);
  }

  Shape* PolymorphicCompositeShape::clone() const
  {
    return new PolymorphicCompositeShape(*this);
  }

  Shape& PolymorphicCompositeShape::asShape() noexcept
  {
    return *this;
  }

  const Shape& PolymorphicCompositeShape::asShape() const noexcept
  {
    return *this;
  }
}
