#include <cmath>
#include <stdexcept>

#include "rectangle.hpp"

namespace babikov
{
  Rectangle::Rectangle(double width, double height, const point_t& center)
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

    data_ = {width, height, center};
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
    const double new_x = data_.pos.x + dx;
    const double new_y = data_.pos.y + dy;

    if (!std::isfinite(dx) || !std::isfinite(dy) || !std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    data_.pos = {new_x, new_y};
  }

  void Rectangle::scale(double coefficient)
  {
    const double new_width = data_.width * coefficient;
    const double new_height = data_.height * coefficient;

    if (!std::isfinite(coefficient) || coefficient <= 0.0 || !std::isfinite(new_width) || !std::isfinite(new_height))
    {
      throw std::invalid_argument("Invalid rectangle scale coefficient");
    }

    data_.width = new_width;
    data_.height = new_height;
  }
}
