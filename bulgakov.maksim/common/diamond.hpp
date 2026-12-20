#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace bulgakov
{
  class Diamond final: public Shape
  {
  public:
    Diamond(double horizontal_diagonal, double vertical_diagonal, point_t center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    double horizontal_diagonal_;
    double vertical_diagonal_;
    point_t center_;
  };
}

#endif
