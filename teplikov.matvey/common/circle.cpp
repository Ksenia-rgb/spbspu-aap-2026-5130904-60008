#include "circle.hpp"

#include <cmath>
#include <stdexcept>

teplikov::Circle::Circle(const point_t& pos, double radius):
  pos_(pos),
  radius_(radius)
{
  if (!std::isfinite(radius) || (radius <= 0.0))
  {
    throw std::invalid_argument("Circle radius must be finite and positive.");
  }
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::invalid_argument("Circle center must have finite coordinates.");
  }
}

double teplikov::Circle::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * radius_ * radius_;
}

teplikov::rectangle_t teplikov::Circle::getFrameRect() const
{
  const double diameter = radius_ + radius_;
  return {diameter, diameter, pos_};
}

void teplikov::Circle::move(const point_t& pos)
{
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::overflow_error("Circle center must have finite coordinates.");
  }
  pos_ = pos;
}

void teplikov::Circle::move(double dx, double dy)
{
  move({pos_.x + dx, pos_.y + dy});
}

void teplikov::Circle::scale(double factor)
{
  if (!std::isfinite(factor) || (factor <= 0.0))
  {
    throw std::invalid_argument("Scale factor must be finite and positive.");
  }
  const double radius = radius_ * factor;
  if (!std::isfinite(radius) || (radius == 0.0))
  {
    throw std::overflow_error("Scaled circle radius is outside the representable range.");
  }
  radius_ = radius;
}

std::unique_ptr< teplikov::Shape > teplikov::Circle::clone() const
{
  return std::unique_ptr< Shape >(new Circle(*this));
}
