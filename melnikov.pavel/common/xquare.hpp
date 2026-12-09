#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "base-types_P6.hpp"
#include "shape_P6.hpp"

namespace melnikov
{
  class Xquare: public Shape
  {
  public:
    Xquare(double, point_t);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double, double) override;
    void move(point_t) override;
    void scale(double) override;
    Shape* clone() const override;

  private:
    xquare_t data_;
  };
}

#endif
