#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace stremetskiy
{
  class Bubble : public Shape
  {
  public:
    Bubble(double, point_t, point_t);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(double, double) override;
    void move(const point_t &) override;

    void scale(double) override;

    Shape *clone() const override;

  private:
    double r_;
    point_t pos_;
    point_t center_;
  };
}

#endif
