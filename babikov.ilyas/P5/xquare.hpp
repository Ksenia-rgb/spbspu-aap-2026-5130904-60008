#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace babikov
{
  class Xquare : public Shape
  {
  public:
    Xquare(double side, const point_t& center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t& position) override;
    void move(double dx, double dy) override;

    void scale(double coefficient) override;

  private:
    xquare_t data_;
  };
}

#endif
