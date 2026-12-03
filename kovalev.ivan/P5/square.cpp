#include "square.hpp"
#include <stdexcept>
#include <cmath>

kovalev::Square::Square(double side, point_t center):
  data_{width, height, center}
{
  if (!std::isfinite(side) || side <= 0.0)
  {
    throw (std::invalid_argument("Side must be positive and finite!"));
  }
  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw(std::invalid_argument("Center arguments must finite!"));
  }
}

double kovalev::Square::getArea() const
{
  return (data_.width * data_.height);
}

kovalev::rectangle_t kovalev::Square::getFrameRect() const
{
  return data_;
}
void kovalev::Square::move(point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw (std::invalid_argument("Position arguments must be finite"));
  }
  data_.pos = position;
}

void kovalev::Square::move(double dx, double dy)
{
  move(point_t{data_.pos.x + dx, data_.pos.y + dy});
}

void kovalev::Square::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw (std::invalid_argument("Scale must be positive and finite"));
  }
  data_.width *= k;
  data_.height *= k;
}
