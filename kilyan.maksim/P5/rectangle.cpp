#include <cmath>
#include <stdexcept>

#include "rectangle.hpp"
namespace kilyan
{
  Rectangle::Rectangle(double width, double height, const point_t& center):
    width_(width),
    height_(height),
    center_(center)
  {
    if (width <= 0.0 || height <= 0.0 || !std::isfinite(width) || !std::isfinite(height))
    {
      throw std::invalid_argument("Invalid rectangle size");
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

  void Rectangle::move(const point_t& pos)
  {
    center_ = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    width_ *= k;
    height_ *= k;
  }
}
