#ifndef DMITRIJ_SQUARE_HPP
#define DMITRIJ_SQUARE_HPP

#include "shape.hpp"

namespace dmitrij
{
  class Square: public Shape
  {
  public:
    Square(const point_t & center, double side);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t center_;
    double side_;
  };
}

#endif
