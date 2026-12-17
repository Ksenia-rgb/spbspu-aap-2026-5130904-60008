#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace savenko {
  class Circle: public Shape {
  public:
    Circle(double radius, point_t center);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double radius_;
    point_t center_;
  };
}

#endif
