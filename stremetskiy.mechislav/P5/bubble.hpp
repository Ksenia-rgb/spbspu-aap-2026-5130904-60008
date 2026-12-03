#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace stremetskiy
{
  class Bubble : public Shape
  {
  public:
    Bubble(double, point_t, point_t);

    double getArea() override;
    rectangle_t getFrameRect() override;

    void move(double, double) override;
    void move(const point_t &) override;

    void scale(double) override;

  private:
    double r_;
    point_t pos_;
    point_t center_;
  };
}

#endif