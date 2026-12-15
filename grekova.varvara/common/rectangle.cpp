#include <cmath>
#include <stdexcept>
#include <string>

#include "rectangle.hpp"

namespace grekova
{
  const std::string ERROR_INVALID_SIZE = "Invalid size parameters";
  const std::string ERROR_INVALID_COORDS = "invalid coordinates";
  const std::string ERROR_SCALE_FACTOR = "Invalid scale factor";

  Rectangle::Rectangle(const point_t & center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(ERROR_INVALID_COORDS);
    }
    if (!std::isfinite(width) || width <= 0.0)
    {
      throw std::invalid_argument(ERROR_INVALID_SIZE);
    }
    if (!std::isfinite(height) || height <= 0.0)
    {
      throw std::invalid_argument(ERROR_INVALID_SIZE);
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument(ERROR_INVALID_COORDS);
    }
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(ERROR_INVALID_COORDS);
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    width_ *= factor;
    height_ *= factor;
  }

  Shape * Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
