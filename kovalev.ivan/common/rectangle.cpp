#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

kovalev::Rectangle::Rectangle(double width, double height, point_t center):
  data_{width, height, center}
{
  if (!std::isfinite(width) || width <= 0.0)
  {
    throw(std::invalid_argument("Width must be positive and finite"));
  }
  if (!std::isfinite(height) || height <= 0.0)
  {
    throw(std::invalid_argument("Height must be positive and finite"));
  }
  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw(std::invalid_argument("Center must be finite"));
  }
}

double kovalev::Rectangle::getArea() const
{
  return data_.width * data_.height;
}

kovalev::rectangle_t kovalev::Rectangle::getFrameRect() const
{
  return data_;
}

void kovalev::Rectangle::move(point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw(std::invalid_argument("Center must be finite"));
  }
  data_.pos = position;
}

void kovalev::Rectangle::move(double dx, double dy)
{
  move(point_t{data_.pos.x + dx, data_.pos.y + dy});
}

void kovalev::Rectangle::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw(std::invalid_argument("Scale must be positive and finite"));
  }
  data_.width *= k;
  data_.height *= k;
}

kovalev::Shape* kovalev::Rectangle::clone() const
{
  return new Rectangle(*this);
}
