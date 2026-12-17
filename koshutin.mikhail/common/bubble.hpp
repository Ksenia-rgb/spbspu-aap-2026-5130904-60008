#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace koshutin
{
  class Bubble: public Shape
  {
  public:
    Bubble(double radius, point_t circle_centre, point_t bubble_centre);
    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(double dx, double dy) override;
    void move(point_t pos) override;
    void scale(double k) override;
    Shape *clone() const override;
  private:
    double radius_;
    point_t circle_centre_;
    point_t bubble_centre_;
  };
}

#endif
