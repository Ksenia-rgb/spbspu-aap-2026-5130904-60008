#include "rectangle.hpp"
#include <stdexcept>

namespace stremetskiy
{
  static const char *INVALIDSIZE = "Invalid width or height of rectangle";
  static const char *INVALIDK = "Invalid coefficient for scale";

  Rectangle::Rectangle(double w, double h, point_t p)
      : width_(w), height_(h), pos_(p)
  {
    if (w <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument(INVALIDSIZE);
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, pos_};
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::move(const point_t &p)
  {
    pos_ = p;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument(INVALIDK);
    }
    width_ *= k;
    height_ *= k;
  }
}
