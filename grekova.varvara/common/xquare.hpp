#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace grekova
{
  class Xquare: public Shape
  {
  public:
    Xquare(const point_t& center, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    point_t center_;
    double side_;
  };
}

#endif
