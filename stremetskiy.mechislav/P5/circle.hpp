#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace stremetskiy
{
  class Circle : public Shape
  {
  public:
    Circle(double, point_t);

    double getArea() override;
    rectangle_t getFrameRect() override;

    void move(double, double) override;
    void move(const point_t &) override;

    void scale(double) override;

  private:
    double r_;
    point_t pos_;
  };
}

#endif