#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace babikov
{
  class Rectangle : public Shape
  {
  public:
    Rectangle(double width, double height, const point_t& center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t& position) override;
    void move(double dx, double dy) override;

    void scale(double coefficient) override;

  private:
    rectangle_t data_;
  };
}

#endif
