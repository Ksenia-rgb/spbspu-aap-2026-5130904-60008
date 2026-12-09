#ifndef GEOMETRY_RECTANGLE_HPP
#define GEOMETRY_RECTANGLE_HPP

#include "shape.hpp"

namespace teplikov
{
  class Rectangle: public Shape
  {
  public:
    explicit Rectangle(const rectangle_t&);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t&) override;
    void move(double, double) override;
    void scale(double) override;

  private:
    rectangle_t rect_;
  };
}

#endif
