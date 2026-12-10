#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace bulgakov
{
  class Diamond final : public Shape
  {
  public:
    Diamond(double horizontalDiagonal, double verticalDiagonal, point_t center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double horizontalDiagonal_;
    double verticalDiagonal_;
    point_t center_;
  };
}

#endif
