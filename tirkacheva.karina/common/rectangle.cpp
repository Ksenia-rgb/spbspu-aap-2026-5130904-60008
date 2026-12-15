#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>
#include <string>
#include "base-types.hpp"

namespace tirkacheva
{
  const std::string inv_width = "Invalid rectangle width";
  const std::string inv_height = "Invalid rectangle height";
  const std::string inv_coords = "Invalid coordinates";
  const std::string inv_scale_fac = "Invalid scale factor";

  Rectangle::Rectangle(double width, double height, point_t center):
    data_{width, height, center}
  {
    if (!std::isfinite(width) || width <= 0.0)
    {
      throw std::invalid_argument(inv_width);
    }
    if (!std::isfinite(height) || height <= 0.0)
    {
      throw std::invalid_argument(inv_height);
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(inv_coords);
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

  void Rectangle::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(inv_coords);
    }
    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Rectangle::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(inv_coords);
    }
    data_.pos = center;
  }

  void Rectangle::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(inv_scale_fac);
    }
    data_.width *= k;
    data_.height *= k;
  }

  Rectangle* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
