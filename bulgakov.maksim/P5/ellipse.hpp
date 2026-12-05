#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace bulgakov
{
  class Ellipse : public Shape
  {
  public:
    Ellipse(double radiusX, double radiusY, point_t center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double radiusX_;
    double radiusY_;
    point_t center_;
  };
}

#endif // ELLIPSE_HPP
