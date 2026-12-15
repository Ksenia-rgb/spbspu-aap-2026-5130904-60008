#include "rectangle.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace malyshev
{
  Rectangle::Rectangle(double width, double height, point_t center):
    data_{width, height, center}
  {
    if (!std::isfinite(width) || !std::isfinite(height) || width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Width and height must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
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

  void Rectangle::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
    data_.pos = position;
  }

  void Rectangle::move(double dx, double dy)
  {
    move(point_t{data_.pos.x + dx, data_.pos.y + dy});
  }

  void Rectangle::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale must be positive and finite");
    }

    const double new_width = data_.width * k;
    const double new_height = data_.height * k;

    if (!std::isfinite(new_width) || !std::isfinite(new_height))
    {
      throw std::invalid_argument("Resulting dimensions must be finite");
    }

    data_.width = new_width;
    data_.height = new_height;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}

void malyshev::printFrame(const Shape& shape)
{
  const malyshev::rectangle_t frame = shape.getFrameRect();
  std::cout << "width = " << frame.width;
  std::cout << ", height = " << frame.height;
  std::cout << ", pos_x = " << frame.pos.x;
  std::cout << ", pos_y = " << frame.pos.y << ".\n";
}

