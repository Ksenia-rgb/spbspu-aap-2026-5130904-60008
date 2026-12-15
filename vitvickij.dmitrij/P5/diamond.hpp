#ifndef DMITRIJ_DIAMOND_HPP
#define DMITRIJ_DIAMOND_HPP

#include "shape.hpp"

namespace dmitrij
{
  class Diamond: public Shape
  {
  public:
    // horizontalDiagonal and verticalDiagonal are the lengths of the diagonals.
    Diamond(const point_t & center, double horizontalDiagonal, double verticalDiagonal);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t center_;
    double horizontalDiagonal_;
    double verticalDiagonal_;
  };
}

#endif
