#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace babikov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;

    virtual Shape* clone() const = 0;

    double getArea() const;
    rectangle_t getFrameRect() const;

    void move(const point_t& position);
    void move(double dx, double dy);

    void scale(double coefficient);

  private:
    virtual double doGetArea() const = 0;
    virtual rectangle_t doGetFrameRect() const = 0;

    virtual void doMove(const point_t& position) = 0;
    virtual void doMove(double dx, double dy) = 0;

    virtual void doScale(double coefficient) = 0;
  };
}

#endif

