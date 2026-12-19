#include "rectangle.hpp"
#include "shape-operations.hpp"

namespace bulgakov
{
  Rectangle::Rectangle(double width, double height, point_t center):
    width_(width),
    height_(height),
    center_(center)
  {
    requirePositive(width_, "Rectangle dimensions must be positive and finite");
    requirePositive(height_, "Rectangle dimensions must be positive and finite");
    requirePoint(center_);
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, center_};
  }

  void Rectangle::move(point_t point)
  {
    requirePoint(point);
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    requirePoint(point_t{dx, dy});
    const point_t next{center_.x + dx, center_.y + dy};
    requirePoint(next);
    center_ = next;
  }

  void Rectangle::scale(double coefficient)
  {
    requirePositive(coefficient, "Scale coefficient must be positive and finite");
    requirePositive(width_ * coefficient, "Scaled rectangle width must be positive and finite");
    requirePositive(height_ * coefficient, "Scaled rectangle height must be positive and finite");
    width_ *= coefficient;
    height_ *= coefficient;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
