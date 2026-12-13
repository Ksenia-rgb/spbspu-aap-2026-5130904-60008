#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace savenko {
  class Bubble: public Shape {
  public:
    Bubble(double radius, point_t circle_center, point_t shape_center);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double radius_;
    point_t circle_center_;
    point_t shape_center_;
  };
}

#endif
