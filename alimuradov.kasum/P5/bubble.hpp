#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace alimuradov
{
  class Bubble : public Shape
  {
  public:
    Bubble(const point_t & center, double radius, const point_t & inner);
    Bubble(double cx, double cy, double radius, double ix, double iy);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    bubble_t data_;
  };
}

#endif
