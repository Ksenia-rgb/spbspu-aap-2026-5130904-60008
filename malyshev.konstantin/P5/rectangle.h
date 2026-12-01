#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "shape.h"

namespace malyshev
{
  class Rectangle : public Shape
  {
  public:
    Rectangle(double width, double height, point_t center);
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

