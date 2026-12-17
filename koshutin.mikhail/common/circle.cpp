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
    if (!std::isfinite(centre_.x) || !std::isfinite(centre_.y))
    {
      throw std::invalid_argument("Invalid centre coordinates of circle");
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
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid move numbers");
    }
    const double new_x = centre_.x + dx;
    const double new_y = centre_.y + dy;
    if (!std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Overflow of coordinates after movement");
    }
    centre_.x = new_x;
    centre_.y = new_y;
  }

  void Circle::move(point_t pos)
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid target pos");
    }
    centre_ = pos;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale number");
    }
    const double new_radius = radius_ * k;
    if (new_radius <= 0.0 || !std::isfinite(new_radius))
    {
      throw std::invalid_argument("Radius is out of range after scalling");
    }
    radius_ = new_radius;
  }

  Shape *Circle::clone() const
  {
    return new Circle(*this);
  }
}
