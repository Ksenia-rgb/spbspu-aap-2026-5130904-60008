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

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  double Rectangle::doGetArea() const
  {
    return data_.width * data_.height;
  }

  rectangle_t Rectangle::doGetFrameRect() const
  {
    return data_;
  }

  void Rectangle::doMove(const point_t& position)
  {
    data_.pos = position;
  }

  void Rectangle::doMove(double dx, double dy)
  {
    const double new_x = data_.pos.x + dx;
    const double new_y = data_.pos.y + dy;

    if (!std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    data_.pos = {new_x, new_y};
  }

  void Rectangle::doScale(double coefficient)
  {
    const double new_width = data_.width * coefficient;
    const double new_height = data_.height * coefficient;

    if (!std::isfinite(new_width) || !std::isfinite(new_height))
    {
      throw std::invalid_argument("Invalid rectangle scale coefficient");
    }

    data_.width = new_width;
    data_.height = new_height;
  }
}

