#include <cmath>
#include <stdexcept>
#include "bubble.hpp"

namespace stremetskiy
{
  static const char *INVALID_R = "Invalid radius of bubble";
  static const char *INVALID_COEFF = "Invalid coefficient of scale";
  const double PI = std::acos(-1.0);
  const double TWO = 2.0;

  Bubble::Bubble(double r, point_t p, point_t cp)
      : r_(r), pos_(p), center_(cp)
  {
    if (r_ <= 0.0)
    {
      throw std::invalid_argument(INVALID_R);
    }
  }

  double Bubble::getArea()
  {
    return PI * r_ * r_;
  }

  rectangle_t Bubble::getFrameRect()
  {
    return rectangle_t{TWO * r_, TWO * r_, pos_};
  }

  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.x += dy;

    center_.x += dx;
    center_.x += dy;
  }

  void Bubble::move(const point_t &p)
  {
    double dx = p.x - pos_.x;
    double dy = p.y - pos_.y;
    move(dx, dy);
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument(INVALID_COEFF);
    }
    r_ *= k;

    center_.x = pos_.x + (center_.x - pos_.x) * k;
    center_.y = pos_.y + (center_.y - pos_.y) * k;
  }
}