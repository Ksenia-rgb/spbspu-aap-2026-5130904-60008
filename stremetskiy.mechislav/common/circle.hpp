#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace stremetskiy
{
  class Circle : public Shape
  {
  public:
    Circle(double, point_t);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(double, double) override;
    void move(const point_t &) override;

    void scale(double) override;

    Shape *clone() const override;

  private:
    double r_;
    point_t pos_;
  };
}

#endif
