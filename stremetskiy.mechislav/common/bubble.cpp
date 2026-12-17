#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace stremetskiy
{
  const char *const INVALID_R = "Invalid radius of bubble";
  const char *const INVALID_K = "Invalid coefficient of scale";
  const char *const INVALID_CENTER_POS = "Invalid position center of mass";
  const double PI = std::acos(-1.0);
  const double TWO = 2.0;

  Bubble::Bubble(double r, point_t p, point_t cp):
    r_(r),
    pos_(p),
    center_(cp)
  {
    if (r_ <= 0.0)
    {
      throw std::invalid_argument(INVALID_R);
    }

    const double dist = std::hypot(pos_.x - center_.x, pos_.y - center_.y);
    if (dist >= r_ || dist == 0.0)
    {
      throw std::invalid_argument(INVALID_CENTER_POS);
    }
  }

  double Bubble::getArea() const
  {
    return PI * r_ * r_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return rectangle_t{TWO * r_, TWO * r_, center_};
  }

  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;

    center_.x += dx;
    center_.y += dy;
  }

  void Bubble::move(const point_t &p)
  {
    const double dx = p.x - pos_.x;
    const double dy = p.y - pos_.y;
    move(dx, dy);
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument(INVALID_K);
    }
    r_ *= k;

    center_.x = pos_.x + (center_.x - pos_.x) * k;
    center_.y = pos_.y + (center_.y - pos_.y) * k;
  }

  Shape *Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
