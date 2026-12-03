#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace stremetskiy
{
  class Shape
  {
  public:
    virtual double getArea() = 0;
    virtual rectangle_t getFrameRect() = 0;

    virtual void move(double, double) = 0;
    virtual void move(const point_t &) = 0;

    virtual void scale(double) = 0;

    virtual ~Shape() = default;
  };
}

#endif