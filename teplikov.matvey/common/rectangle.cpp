#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

teplikov::Rectangle::Rectangle(const rectangle_t& rect):
  rect_(rect)
{
  if (!std::isfinite(rect.width) || !std::isfinite(rect.height) || (rect.width <= 0.0) || (rect.height <= 0.0))
  {
    throw std::invalid_argument("Rectangle dimensions must be finite and positive.");
  }
  if (!std::isfinite(rect.pos.x) || !std::isfinite(rect.pos.y))
  {
    throw std::invalid_argument("Rectangle center must have finite coordinates.");
  }
}

double teplikov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

teplikov::rectangle_t teplikov::Rectangle::getFrameRect() const
{
  return rect_;
}

void teplikov::Rectangle::move(const point_t& pos)
{
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::overflow_error("Rectangle center must have finite coordinates.");
  }
  rect_.pos = pos;
}

void teplikov::Rectangle::move(double dx, double dy)
{
  move({rect_.pos.x + dx, rect_.pos.y + dy});
}

void teplikov::Rectangle::scale(double factor)
{
  if (!std::isfinite(factor) || (factor <= 0.0))
  {
    throw std::invalid_argument("Scale factor must be finite and positive.");
  }
  const double width = rect_.width * factor;
  const double height = rect_.height * factor;
  if (!std::isfinite(width) || !std::isfinite(height) || (width == 0.0) || (height == 0.0))
  {
    throw std::overflow_error("Scaled rectangle dimensions are outside the representable range.");
  }
  rect_.width = width;
  rect_.height = height;
}

std::unique_ptr< teplikov::Shape > teplikov::Rectangle::clone() const
{
  return std::unique_ptr< Shape >(new Rectangle(*this));
}
