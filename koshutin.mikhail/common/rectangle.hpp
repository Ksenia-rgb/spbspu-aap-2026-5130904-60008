#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace koshutin
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, point_t centre);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(point_t pos) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    point_t centre_;
    double width_;
    double height_;
  };
}

#endif
