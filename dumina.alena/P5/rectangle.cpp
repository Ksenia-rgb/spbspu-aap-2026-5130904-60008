#include "rectangle.hpp"

#include <stdexcept>
#include <string>
namespace dumina
{
  namespace
  {
    const std::string ERROR_RECTANGLE_SIZE = "Rectangle: width and height must be positive";
    const std::string ERROR_SCALE_FACTOR = "Rectangle: scale factor must be positive";
  }

  Rectangle::Rectangle(const point_t& center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    if (width <= 0.0 || height <= 0.0)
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
    if (factor <= 0.0)
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    width_ *= factor;
    height_ *= factor;
  }

}
