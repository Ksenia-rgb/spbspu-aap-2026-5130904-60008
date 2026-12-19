#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "composite.hpp"

namespace teplikov
{
  class CompositeShape: public Shape, public Composite
  {
  public:
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &) override;
    void move(double, double) override;
    void scale(double) override;
  };
}

#endif
