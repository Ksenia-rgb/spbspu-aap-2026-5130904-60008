#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace savenko {
  class Rectangle: public Shape {
  public:
    Rectangle(double width, double height, point_t center);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    rectangle_t data_;
  };
}

#endif
