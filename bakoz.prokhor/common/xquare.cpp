#include "xquare.hpp"
#include <cmath>
#include <stdexcept>

bakoz::Xquare::Xquare(double side, point_t center):
  side_(side),
  center_(center)
{
  if (!std::isfinite(side) || side <= 0.0)
  {
    throw std::invalid_argument("Side must be positive and finite");
  }
  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw std::invalid_argument("Coordinates must be finite");
  }
}

double bakoz::Xquare::getArea() const
{
  return side_ * side_;
}

bakoz::rectangle_t bakoz::Xquare::getFrameRect() const
{
  constexpr double two = 2.0;
  const double diagonal = side_ * std::sqrt(two);
  return rectangle_t{diagonal, diagonal, center_};
}

void bakoz::Xquare::move(point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw std::invalid_argument("Coordinates must be finite");
  }
  center_ = position;
}

void bakoz::Xquare::move(double dx, double dy)
{
  move(point_t{center_.x + dx, center_.y + dy});
}

void bakoz::Xquare::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Scale must be positive and finite");
  }
  side_ *= k;
}

bakoz::Shape* bakoz::Xquare::clone() const
{
  return new Xquare(*this);
}
