#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  Rectangle::Rectangle(double width, double height, point_t center):
    width_(width),
    height_(height),
    center_(center)
  {
    if (!std::isfinite(width) || !std::isfinite(height) ||
        width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Rectangle dimensions must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Rectangle center must be finite");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, center_};
  }

  void Rectangle::move(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Rectangle position must be finite");
    }
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Rectangle offset must be finite");
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive and finite");
    }
    width_ *= coefficient;
    height_ *= coefficient;
  }
}
