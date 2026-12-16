#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace ajdarbekov
{
  class Circle: public Shape
  {
  public:
    Circle(double, point_t);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t) override;
    void move(double, double) override;
    void scale(double) override;
    Shape* clone() const override;

  private:
    circle_t data_;
  };
}

#endif
