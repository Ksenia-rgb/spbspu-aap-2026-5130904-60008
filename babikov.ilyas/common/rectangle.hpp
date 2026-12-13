#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace babikov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, const point_t& center);

    Shape* clone() const override;

  private:
    rectangle_t data_;

    double doGetArea() const override;
    rectangle_t doGetFrameRect() const override;

    void doMove(const point_t& position) override;
    void doMove(double dx, double dy) override;

    void doScale(double coefficient) override;
  };
}

#endif

