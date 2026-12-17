#include "rectangle.hpp"
#include <stdexcept>

namespace alimuradov
{
  Rectangle::Rectangle(double width, double height, const point_t &pos):
    data_{width, height, pos}
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Rectangle: width and height must be positive");
    }
  }

  double Rectangle::getArea() const
  {
    return data_.width * data_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return data_;
  }

  void Rectangle::move(const point_t &pos)
  {
    data_.pos = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Rectangle::scale: coefficient must be positive");
    }
    data_.width *= k;
    data_.height *= k;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
