#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>
#include <string>

namespace dumina
{
  namespace
  {
    const std::string ERROR_RECTANGLE_CENTER = "Rectangle: center must be finite";
    const std::string ERROR_RECTANGLE_SIZE = "Rectangle: width and height must be finite and positive";
    const std::string ERROR_SCALE_FACTOR = "Rectangle: scale factor must be finite and  positive";

    bool isPositiveFinite(double value)
    {
      return std::isfinite(value) && value > 0.0;
    }

    bool isFinitePoint(const point_t& point)
    {
      return std::isfinite(point.x) && std::isfinite(point.y);
    }
  }

  Rectangle::Rectangle(const point_t& center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    if (!isFinitePoint(center))
    {
      throw std::invalid_argument(ERROR_RECTANGLE_CENTER);
    }
    if (!isPositiveFinite(width) || !isPositiveFinite(height))
    {
      throw std::invalid_argument(ERROR_RECTANGLE_SIZE);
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

  void Rectangle::move(const point_t& point)
  {
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (!isPositiveFinite(factor))
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    width_ *= factor;
    height_ *= factor;
  }
  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

}
