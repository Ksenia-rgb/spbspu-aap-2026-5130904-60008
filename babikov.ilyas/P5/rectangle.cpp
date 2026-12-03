
#include <cmath>
#include <stdexcept>

#include "rectangle.hpp"

namespace babikov
{
  Rectangle::Rectangle(double width, double height, const point_t& center):
    data_{width, height, center}
  {
    if (!std::isfinite(width) || width <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle width");
    }

    if (!std::isfinite(height) || height <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle height");
    }

    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Invalid rectangle coordinates");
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

  void Rectangle::move(const point_t& position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Invalid destination point");
    }

    data_.pos = position;
  }

  void Rectangle::move(double dx, double dy)
  {
    const double newX = data_.pos.x + dx;
    const double newY = data_.pos.y + dy;

    if (!std::isfinite(dx) || !std::isfinite(dy) ||
        !std::isfinite(newX) || !std::isfinite(newY))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    data_.pos = {newX, newY};
  }

  void Rectangle::scale(double coefficient)
  {
    const double newWidth = data_.width * coefficient;
    const double newHeight = data_.height * coefficient;

    if (!std::isfinite(coefficient) || coefficient <= 0.0 ||
        !std::isfinite(newWidth) || !std::isfinite(newHeight))
    {
      throw std::invalid_argument("Invalid rectangle scale coefficient");
    }

    data_.width = newWidth;
    data_.height = newHeight;
  }
}
