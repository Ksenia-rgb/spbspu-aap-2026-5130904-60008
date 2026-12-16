#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace tirkacheva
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
    Xquare* clone() const override;

  private:
    double side_;
    point_t pos_;
  };
}

#endif
