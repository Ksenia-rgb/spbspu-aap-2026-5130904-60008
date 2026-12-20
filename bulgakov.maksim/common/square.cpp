#include "square.hpp"
#include "shape-operations.hpp"

namespace bulgakov
{
  Square::Square(double side, point_t center):
    side_(side),
    center_(center)
  {
    requirePositive(side_, "Square side must be positive and finite");
    requirePoint(center_);
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return rectangle_t{side_, side_, center_};
  }

  void Square::move(point_t position)
  {
    requirePoint(position);
    center_ = position;
  }

  void Square::move(double dx, double dy)
  {
    requirePoint(point_t{dx, dy});
    const point_t next{center_.x + dx, center_.y + dy};
    requirePoint(next);
    center_ = next;
  }

  void Square::scale(double k)
  {
    requirePositive(k, "Scale must be positive and finite");
    requirePositive(side_ * k, "Scaled square side must be positive and finite");
    side_ *= k;
  }

  Shape *Square::clone() const
  {
    return new Square(*this);
  }
}
