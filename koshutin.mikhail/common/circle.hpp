#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace koshutin
{
  class Circle: public Shape
  {
  public:
    Circle(double radius, point_t centre);
    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(double dx, double dy) override;
    void move(point_t pos) override;
    void scale(double k) override;
    Shape *clone() const override;
  private:
    point_t centre_;
    double radius_;
  };
}

#endif
