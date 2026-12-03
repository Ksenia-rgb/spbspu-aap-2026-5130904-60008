#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace koshutin
{
  Bubble::Bubble(double radius, point_t circle_centre, point_t bubble_centre):
    radius_(radius),
    circle_centre_(circle_centre),
    bubble_centre_(bubble_centre)
  {
    if (radius <= 0.0 || !std::isfinite(radius))
    {
      throw std::invalid_argument("Invalid radius of bubble");
    }
    const double dx = bubble_centre_.x - circle_centre_.x;
    const double dy = bubble_centre_.y - circle_centre_.y;
    if (dx * dx + dy * dy >= radius * radius || dx * dx + dy * dy <= 0.0)
    {
      throw std::invalid_argument("Bubble centre must be inside circle");
    }
  }
  double Bubble::getArea() const
  {
    const double pi = 3.141592653589793;
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    const double two = 2.0;
    return {two * radius_, two * radius_, circle_centre_};
  }

  void Bubble::move(double dx, double dy)
  {
    circle_centre_.x += dx;
    circle_centre_.y += dy;
    bubble_centre_.x += dx;
    bubble_centre_.y += dy;
  }

  void Bubble::move(point_t pos)
  {
    move(pos.x - bubble_centre_.x, pos.y - bubble_centre_.y);
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0 || (!std::isfinite(k)))
    {
      throw std::invalid_argument("Invalid scale number");
    }
    circle_centre_.x = bubble_centre_.x + (circle_centre_.x - bubble_centre_.x) * k;
    circle_centre_.y = bubble_centre_.y + (circle_centre_.y - bubble_centre_.y) * k;
    radius_ *= k;
  }
};


