#ifndef POLYMORPHIC_COMPOSITE_HPP
#define POLYMORPHIC_COMPOSITE_HPP

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "composite-shape.hpp"

namespace tirkacheva
{
  class PolyComposite: public Shape, public CompositeShape
  {
  public:
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double, double) override;
    void move(point_t) override;
    void scale(double) override;
    PolyComposite* clone() const override;
  };
}

#endif
