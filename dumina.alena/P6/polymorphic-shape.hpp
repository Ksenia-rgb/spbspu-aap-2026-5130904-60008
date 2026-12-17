#ifndef POLYMORPHIC_SHAPE_HPP
#define POLYMORPHIC_SHAPE_HPP

#include "../common/shape.hpp"
#include "composite-shape.hpp"

namespace dumina
{
  class PolymorphicCompositeShape: public Shape, public CompositeShape
  {
  public:
    PolymorphicCompositeShape() = default;
    explicit PolymorphicCompositeShape(const CompositeShape& shapes);
    explicit PolymorphicCompositeShape(CompositeShape&& shapes);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

    Shape& asShape() noexcept;
    const Shape& asShape() const noexcept;
  };
}

#endif
