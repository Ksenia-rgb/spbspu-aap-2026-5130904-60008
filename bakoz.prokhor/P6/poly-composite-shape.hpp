#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include "composite-shape.hpp"
#include "../common/shape.hpp"

namespace bakoz
{
  class PolyCompositeShape: public Shape, public CompositeShape
  {
  public:
    PolyCompositeShape() = default;
    PolyCompositeShape(const PolyCompositeShape& other) = default;
    PolyCompositeShape(PolyCompositeShape&& other) noexcept = default;

    PolyCompositeShape& operator=(const PolyCompositeShape& other) = default;
    PolyCompositeShape& operator=(PolyCompositeShape&& other) noexcept = default;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  };
}

#endif
