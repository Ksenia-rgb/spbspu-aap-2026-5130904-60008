#include "square.hpp"
#include <stdexcept>
#include <cmath>

kovalev::Square::Square(double side, point_t center):
  side_(side),
  center_(center)
{
  if (!std::isfinite(side) || side <= 0.0)
  {
    throw(std::invalid_argument("Side must be positive and finite!"));
  }
  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw(std::invalid_argument("Center arguments must finite!"));
  }
}

double kovalev::Square::getArea() const
{
  return side_ * side_;
}

kovalev::rectangle_t kovalev::Square::getFrameRect() const
{
  return kovalev::rectangle_t{side_, side_, center_};
}

void kovalev::Square::move(point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw(std::invalid_argument("Position arguments must be finite"));
  }
  center_ = position;
}

void kovalev::Square::move(double dx, double dy)
{
  move(point_t{center_.x + dx, center_.y + dy});
}

void kovalev::Square::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw(std::invalid_argument("Scale must be positive and finite"));
  }
  side_ *= k;
}

kovalev::Shape* kovalev::Square::clone() const
{
  return new Square(*this);
}
