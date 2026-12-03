#include "circle.hpp"
#include <cmath>
#include <stdexcept>

namespace koshutin
{
  Circle::Circle(double radius, point_t centre):
    centre_(centre),
    radius_(radius)
  {
    if (radius_ <= 0.0 || !std::isfinite(radius_))
    {
      throw std::invalid_argument("Invalid radius of circle");
    }
  }

  double Circle::getArea() const
  {
    const double pi = 3.141592653589793;
    return pi * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    const double two = 2.0;
    return {two * radius_, two * radius_, centre_};
  }

  void Circle::move(double dx, double dy)
  {
    centre_.x += dx;
    centre_.y += dy;
  }

  void Circle::move(point_t pos)
  {
    move(pos.x - centre_.x, pos.y - centre_.y);
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale number");
    }
    radius_ *= k;
  }
}
