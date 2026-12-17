#ifndef CIRCLE_CPP
#define CIRCLE_CPP

#include "circle.hpp"

#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"

namespace hedeya
{
  namespace
  {
    constexpr double PI = 3.14159265358979323846;
    constexpr double FULL_CIRCLE = 2.0;
  }
}

hedeya::Circle::Circle(const point_t& center, double radius):
  center_(center),
  radius_(radius)
{
  if (radius <= 0.0)
  {
    throw std::invalid_argument("Circle radius must be positive");
  }
}

double hedeya::Circle::getArea() const
{
  return PI * radius_ * radius_;
}

hedeya::rectangle_t hedeya::Circle::getFrameRect() const
{
  const double diameter = FULL_CIRCLE * radius_;
  return rectangle_t{diameter, diameter, center_};
}

void hedeya::Circle::move(const point_t& position)
{
  center_ = position;
}

void hedeya::Circle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void hedeya::Circle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Circle scale factor must be positive");
  }
  radius_ *= factor;
}

hedeya::Shape* hedeya::Circle::clone() const
{
  return new Circle(*this);
}

#endif
