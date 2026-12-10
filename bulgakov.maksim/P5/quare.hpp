#ifndef QUARE_HPP
#define QUARE_HPP

#include "shape.hpp"

namespace bulgakov
{
  class Quare final : public Shape
  {
  public:
    Quare(double side, point_t center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double side_;
    point_t center_;
  };
}

#endif
