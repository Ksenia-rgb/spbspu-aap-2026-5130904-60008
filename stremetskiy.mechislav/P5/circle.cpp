#include <cmath>
#include <stdexcept>
#include "circle.hpp"

namespace stremetskiy
{
  static const char * INVALID_R = "Invalid radius of circle";
  static const char * INVALID_COEFF = "Invalid coefficient of scale";
  const double PI = std::acos(-1.0);
  const double TWO = 2.0;

  Circle::Circle(double r, point_t p)
      : r_(r), pos_(p)
  {
    if (r_ <= 0.0)
    {
      throw std::invalid_argument(INVALID_R);
    }
  }

  double Circle::getArea()
  {
    return PI * r_ * r_;
  }

  rectangle_t Circle::getFrameRect()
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
      throw std::invalid_argument(INVALID_COEFF);
    }
    r_ *= k;
  }
}
