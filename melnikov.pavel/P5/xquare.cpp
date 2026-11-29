
#include <cmath>
#include <stdexcept>
#include <string>

#include "base-types.hpp"
#include "xquare.hpp"

namespace melnikov
{
  const std::string inv_side = "Invalid xquare side";
  const std::string inv_coords = "Invalid coordinates";
  const std::string inv_scale_fac = "Invalid scale factor";

  constexpr double two = 2.0;

  Xquare::Xquare(double side, point_t center):
    data_{side, center}
  {
    if (!std::isfinite(side) || side <= 0.0)
    {
      throw std::invalid_argument(inv_side);
    }

    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(inv_coords);
    }
  }

  double Xquare::getArea() const
  {
    return data_.side * data_.side;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    return rectangle_t{data_.side * std::sqrt(two), data_.side * std::sqrt(two), data_.pos};
  }

  void Xquare::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(inv_coords);
    }

    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Xquare::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(inv_coords);
    }

    data_.pos = center;
  }

  void Xquare::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(inv_scale_fac);
    }

    data_.side *= k;
  }
}

