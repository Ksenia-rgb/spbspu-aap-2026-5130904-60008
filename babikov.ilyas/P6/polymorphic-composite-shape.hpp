#ifndef POLYMORPHIC_COMPOSITE_SHAPE_HPP
#define POLYMORPHIC_COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include "composite-shape.hpp"

namespace babikov
{
  class PolymorphicCompositeShape: public CompositeShape, public Shape
  {
  public:
    PolymorphicCompositeShape() noexcept = default;
    PolymorphicCompositeShape(const PolymorphicCompositeShape& other);
    PolymorphicCompositeShape(PolymorphicCompositeShape&& other) noexcept;
    PolymorphicCompositeShape(const CompositeShape& other);
    PolymorphicCompositeShape(CompositeShape&& other) noexcept;

    PolymorphicCompositeShape& operator=(
      const PolymorphicCompositeShape& other
    ) = default;
    PolymorphicCompositeShape& operator=(
      PolymorphicCompositeShape&& other
    ) noexcept = default;

    Shape* clone() const override;

  private:
    double doGetArea() const override;
    rectangle_t doGetFrameRect() const override;

    void doMove(const point_t& position) override;
    void doMove(double dx, double dy) override;

    void doScale(double coefficient) override;
  };
}

#endif

