#include <string>
#include <stdexcept>
#include <cmath>

#include "rectangle.hpp"

namespace ajdarbekov
{
  const std::string INVALID_WIDTH = "Invalid width of rectangle";
  const std::string INVALID_HEIGHT = "Invalid height of rectangle";
  const std::string INVALID_COORDINATES = "Invalid coordinates of rectangle";
  const std::string INVALID_PARAMETER = "Invalid parameter of scale";

  Rectangle::Rectangle(double width, double height, point_t center):
    data_{width, height, center}
  {
    if (!std::isfinite(width) || width <= 0.0)
    {
      throw std::invalid_argument(INVALID_WIDTH);
    }
    if (!std::isfinite(height) || height <= 0.0)
    {
      throw std::invalid_argument(INVALID_HEIGHT);
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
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

  void Rectangle::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
    }

    data_.pos = center;
  }

  void Rectangle::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
    }

    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(INVALID_PARAMETER);
    }

    data_.height *= k;
    data_.width *= k;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
