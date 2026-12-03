#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

namespace koshutin
{
  Rectangle::Rectangle(double width, double height, point_t centre):
    centre_(centre),
    width_(width),
    height_(height)
  {
    if (height_ <= 0.0 || width_ <= 0.0 || !std::isfinite(height_) || !std::isfinite(width_))
    {
      throw std::invalid_argument("Invalid side(s) of rectangle");
    }
  }

  double Rectangle::getArea() const
  {
    return height_ * width_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, centre_};
  }

  void Rectangle::move(double dx, double dy)
  {
    centre_.x += dx;
    centre_.y += dy;
  }

  void Rectangle::move(point_t pos)
  {
    centre_.x = pos.x;
    centre_.y = pos.y;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale number");
    }
    height_ *= k;
    width_ *= k;
  }
}
