#include "bubble.hpp"

#include <cmath>
#include <stdexcept>

namespace alimuradov
{
  constexpr double two = 2.0;

  Bubble::Bubble(const point_t & center, double radius, const point_t & inner) :
    data_{radius, center, inner}
  {
    if (radius <= 0.0)
    {
      throw std::invalid_argument("Bubble: radius must be positive");
    }
    const double dx = data_.pos.x - data_.center.x;
    const double dy = data_.pos.y - data_.center.y;
    if (std::sqrt(dx * dx + dy * dy) >= data_.radius)
    {
      throw std::invalid_argument("Bubble: inner point must be strictly inside the circle");
    }
  }

  Bubble::Bubble(double cx, double cy, double radius, double ix, double iy) :
    Bubble({cx, cy}, radius, {ix, iy})
  {}

  double Bubble::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * data_.radius * data_.radius;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {two * data_.radius, two * data_.radius, data_.center};
  }

  void Bubble::move(const point_t & pos)
  {
    move(pos.x - data_.pos.x, pos.y - data_.pos.y);
  }

  void Bubble::move(double dx, double dy)
  {
    data_.center.x += dx;
    data_.center.y += dy;
    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Bubble::scale: coefficient must be positive");
    }
    data_.center.x = data_.pos.x + (data_.center.x - data_.pos.x) * k;
    data_.center.y = data_.pos.y + (data_.center.y - data_.pos.y) * k;
    data_.radius *= k;
  }
}
