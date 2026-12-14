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
    const bool valid_circle = std::isfinite(circle_centre_.x) && std::isfinite(circle_centre_.y);
    const bool valid_bubble = std::isfinite(bubble_centre_.x) && std::isfinite(bubble_centre_.y);
    if (!valid_circle || !valid_bubble)
    {
      throw std::invalid_argument("Invalid centre coordinates of bubble");
    }
    const double dx = bubble_centre_.x - circle_centre_.x;
    const double dy = bubble_centre_.y - circle_centre_.y;
    const double dist = std::hypot(dx, dy);
    if (!std::isfinite(dist) || dist >= radius_ || dist <= 0.0)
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
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid shift values");
    }
    const double new_circle_x = circle_centre_.x + dx;
    const double new_circle_y = circle_centre_.y + dy;
    const double new_bubble_x = bubble_centre_.x + dx;
    const double new_bubble_y = bubble_centre_.y + dy;
    const bool valid_circle = std::isfinite(new_circle_x) && std::isfinite(new_circle_y);
    const bool valid_bubble = std::isfinite(new_bubble_x) && std::isfinite(new_bubble_y);
    if (!valid_circle || !valid_bubble)
    {
      throw std::invalid_argument("Coordinates overflow after move");
    }
    circle_centre_.x = new_circle_x;
    circle_centre_.y = new_circle_y;
    bubble_centre_.x = new_bubble_x;
    bubble_centre_.y = new_bubble_y;
  }

  void Bubble::move(point_t pos)
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid target position");
    }
    move(pos.x - bubble_centre_.x, pos.y - bubble_centre_.y);
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0 || (!std::isfinite(k)))
    {
      throw std::invalid_argument("Invalid scale number");
    }
    const double new_circle_x = bubble_centre_.x + (circle_centre_.x - bubble_centre_.x) * k;
    const double new_circle_y = bubble_centre_.y + (circle_centre_.y - bubble_centre_.y) * k;
    const double new_radius = radius_ * k;
    if (new_radius <= 0.0 || !std::isfinite(new_radius) || !std::isfinite(new_circle_x) || !std::isfinite(new_circle_y))
    {
      throw std::invalid_argument("Values out of range after scale");
    }
    circle_centre_.x = new_circle_x;
    circle_centre_.y = new_circle_y;
    radius_ = new_radius;
  }
  
  Shape *Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
