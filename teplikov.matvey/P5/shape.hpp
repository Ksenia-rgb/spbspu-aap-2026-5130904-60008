#ifndef GEOMETRY_SHAPE_HPP
#define GEOMETRY_SHAPE_HPP

#include "base-types.hpp"

namespace teplikov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t&) = 0;
    virtual void move(double, double) = 0;
    virtual void scale(double) = 0;
  };
}

#endif
