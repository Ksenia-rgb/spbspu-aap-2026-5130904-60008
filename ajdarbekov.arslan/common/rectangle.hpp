#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace ajdarbekov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double, double, point_t);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t) override;
    void move(double, double) override;
    void scale(double) override;
    Shape* clone() const override;

  private:
    rectangle_t data_;
  };
}

#endif
