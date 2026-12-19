#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace babikov
{
  class Xquare: public Shape
  {
  public:
    Xquare(double side, const point_t& center);

    Shape* clone() const override;

  private:
    xquare_t data_;

    double doGetArea() const override;
    rectangle_t doGetFrameRect() const override;

    void doMove(const point_t& position) override;
    void doMove(double dx, double dy) override;

    void doScale(double coefficient) override;
  };
}

#endif

