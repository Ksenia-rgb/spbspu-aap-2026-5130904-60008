#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types_P6.hpp"
#include "shape_P6.hpp"

namespace melnikov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double, double, point_t);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double, double) override;
    void move(point_t) override;
    void scale(double) override;
    Shape* clone() const override;

  private:
    rectangle_t data_;
  };
}

#endif
