#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace stremetskiy
{
  class Rectangle : public Shape
  {
  public:
    Rectangle(double, double, point_t);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(double, double) override;
    void move(const point_t &) override;

    void scale(double) override;

    Shape *clone() const override;

  private:
    double width_;
    double height_;
    point_t pos_;
  };
}

#endif
