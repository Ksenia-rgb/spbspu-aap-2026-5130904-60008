#ifndef SAVENKO_BUBBLE_HPP
#define SAVENKO_BUBBLE_HPP

#include "shape.hpp"

namespace savenko {
  class Bubble: public Shape {
  public:
    Bubble(double radius, point_t circleCenter, point_t shapeCenter);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double radius_;
    point_t circleCenter_;
    point_t shapeCenter_;
  };
}

#endif
