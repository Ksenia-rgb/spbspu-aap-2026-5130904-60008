#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

bakoz::Rectangle::Rectangle(double width, double height, point_t center):
  data_{width, height, center}
{
  if (!std::isfinite(width) || width <= 0.0)
  {
    throw std::invalid_argument("width must be positive and finite");
  }
  if (!std::isfinite(height) || height <= 0.0)
  {
    throw std::invalid_argument("height must be positive and finite");
  }
  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw std::invalid_argument("coordinates must be finite");
  }
}

double bakoz::Rectangle::getArea() const
{
  return data_.width * data_.height;
}

bakoz::rectangle_t bakoz::Rectangle::getFrameRect() const
{
  return data_;
}

void bakoz::Rectangle::move(point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw std::invalid_argument("coordinates must be finite");
  }
  data_.pos = position;
}

void bakoz::Rectangle::move(double dx, double dy)
{
  move(point_t{data_.pos.x + dx, data_.pos.y + dy});
}

void bakoz::Rectangle::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("scale must be positive and finite");
  }
  data_.width *= k;
  data_.height *= k;
}

bakoz::Shape* bakoz::Rectangle::clone() const
{
  return new Rectangle(*this);
}
