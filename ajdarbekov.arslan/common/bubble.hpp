#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace ajdarbekov
{
  class Bubble: public Shape
  {
  public:
    Bubble(double, point_t);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t) override;
    void move(double, double) override;
    void scale(double) override;
    Shape* clone() const override;

  private:
    bubble_t data_;
  };
}

#endif
