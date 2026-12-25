#include "rectangle.hpp"
#include <stdexcept>

shapes::Rectangle::Rectangle(double width, double height, const point_t& pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if ((width_ <= 0.0) || (height_ <= 0.0))
  {
    throw std::invalid_argument("Width and height must be positive");
  }
}

double shapes::Rectangle::getArea() const
{
  return width_ * height_;
}

shapes::rectangle_t shapes::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void shapes::Rectangle::move(const point_t& pos)
{
  pos_ = pos;
}

void shapes::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void shapes::Rectangle::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Coefficient must be positive");
  }
  width_ *= coefficient;
  height_ *= coefficient;
}
