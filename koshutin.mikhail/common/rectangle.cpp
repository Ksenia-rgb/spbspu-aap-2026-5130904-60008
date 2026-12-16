#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>
#include <iostream>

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
    if (!std::isfinite(centre_.x) || !std::isfinite(centre_.y))
    {
      throw std::invalid_argument("Invalid centre coordinates of rectangle");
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
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid shift numbers");
    }
    const double new_x = centre_.x + dx;
    const double new_y = centre_.y + dy;
    if (!std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Overflow of coordiantes after movement");
    }
    centre_.x = new_x;
    centre_.y = new_y;
  }

  void Rectangle::move(point_t pos)
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid target pos");
    }
    centre_ = pos;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale number");
    }
    const double new_width = width_ * k;
    const double new_height = height_ * k;
    if (new_width <= 0.0 || new_height <= 0.0 || !std::isfinite(new_width) || !std::isfinite(new_height))
    {
      throw std::invalid_argument("Dimensions are out of range after scalling");
    }
    width_ = new_width;
    height_ = new_height;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}

void koshutin::printFrame(cinst Shape& shape)
{
  const rectangle_t frame = shape.getFrameRect();
  
  std::cout << "width = " << frame.width;
  std::cout << ", height = " << frame.height;
  std::cout << ", pos_x = " << frame.pos.x;
  std::cout << ", pos_y = " << frame.pos.y << "\n";
}
