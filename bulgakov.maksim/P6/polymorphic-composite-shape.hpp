#ifndef POLYMORPHIC_COMPOSITE_SHAPE_HPP
#define POLYMORPHIC_COMPOSITE_SHAPE_HPP

#include "composite-shape.hpp"
#include "../common/shape.hpp"

namespace bulgakov
{
  class PolymorphicCompositeShape final: public CompositeShape, public Shape
  {
  public:
    PolymorphicCompositeShape() = default;
    PolymorphicCompositeShape(const CompositeShape &other);
    PolymorphicCompositeShape(CompositeShape &&other) noexcept;
    PolymorphicCompositeShape(const PolymorphicCompositeShape &other) = default;
    PolymorphicCompositeShape(PolymorphicCompositeShape &&other) noexcept = default;
    ~PolymorphicCompositeShape() override = default;

    PolymorphicCompositeShape &operator=(const PolymorphicCompositeShape &other) = default;
    PolymorphicCompositeShape &operator=(PolymorphicCompositeShape &&other) noexcept = default;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape *clone() const override;
  };
}

#endif
