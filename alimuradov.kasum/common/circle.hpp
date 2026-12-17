#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace alimuradov
{
  class Circle : public Shape
  {
  public:
    explicit Circle(double radius);
    Circle(const point_t & pos, double radius);
    Circle(double x, double y, double radius);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape * clone() const override;

  private:
    circle_t data_;
  };
}

#endif
