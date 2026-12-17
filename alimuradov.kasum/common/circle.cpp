#include "circle.hpp"
#include <stdexcept>

namespace alimuradov
{
  constexpr double pi = 3.14159265358979323846;
  constexpr double two = 2.0;

  Circle::Circle(double radius)
      : Circle({0.0, 0.0}, radius)
  {}

  Circle::Circle(const point_t &pos, double radius)
      : data_{radius, pos}
  {
    if (radius <= 0.0)
    {
      throw std::invalid_argument("Circle: radius must be positive");
    }
  }

  Circle::Circle(double x, double y, double radius)
      : Circle({x, y}, radius)
  {}

  double Circle::getArea() const
  {
    return pi * data_.radius * data_.radius;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return {two * data_.radius, two * data_.radius, data_.pos};
  }

  void Circle::move(const point_t &pos)
  {
    data_.pos = pos;
  }

  void Circle::move(double dx, double dy)
  {
    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Circle::scale: coefficient must be positive");
    }
    data_.radius *= k;
  }

  Shape *Circle::clone() const
  {
    return new Circle(*this);
  }
}
