#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types_P6.hpp"

namespace melnikov
{
  class Shape
  {
  public:
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(double, double) = 0;
    virtual void move(point_t) = 0;
    virtual void scale(double) = 0;
    virtual Shape* clone() const = 0;
    virtual ~Shape() = default;
  };
}

#endif
