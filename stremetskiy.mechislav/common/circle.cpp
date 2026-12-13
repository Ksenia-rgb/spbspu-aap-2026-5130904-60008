#include "circle.hpp"
#include <cmath>
#include <stdexcept>

namespace stremetskiy
{
  const char *const INVALID_R = "Invalid radius of circle";
  const char *const INVALID_K = "Invalid coefficient of scale";
  const double PI = std::acos(-1.0);
  const double TWO = 2.0;

  Circle::Circle(double r, point_t p):
    r_(r),
    pos_(p)
  {
    if (r_ <= 0.0)
    {
      throw std::invalid_argument(INVALID_R);
    }
  }

  double Circle::getArea() const
  {
    return PI * r_ * r_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return rectangle_t{TWO * r_, TWO * r_, pos_};
  }

  void Circle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Circle::move(const point_t &p)
  {
    pos_ = p;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument(INVALID_K);
    }
    r_ *= k;
  }

  Shape *Circle::clone() const
  {
    return new Circle(*this);
  }
}
