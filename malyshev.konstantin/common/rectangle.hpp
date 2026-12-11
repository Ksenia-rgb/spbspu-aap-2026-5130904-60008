#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <common/shape.hpp>

namespace malyshev
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, point_t center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    rectangle_t data_;
  };
}

#endif

