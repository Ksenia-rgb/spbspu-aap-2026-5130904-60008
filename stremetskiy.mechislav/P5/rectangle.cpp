#include <stdexcept>

#include "rectangle.hpp"

namespace stremetskiy
{
  static const char * INVALID_SIZE = "Invalid width or height of rectangle";
  static const char * INVALID_COEFF = "Invalid coefficient for scale";

  Rectangle::Rectangle(double w, double h, point_t p)
      : width_(w), height_(h), pos_(p)
  {
    if (w <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument(INVALID_SIZE);
    }
  }

  double Rectangle::getArea()
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect()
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
      throw std::invalid_argument(INVALID_COEFF);
    }
    width_ *= k;
    height_ *= k;
  }
}
