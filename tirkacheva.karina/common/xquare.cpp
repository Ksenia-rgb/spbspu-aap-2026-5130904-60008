#include "xquare.hpp"
#include <cmath>
#include <stdexcept>
#include <string>
#include "base-types.hpp"

namespace tirkacheva
{
  const std::string inv_side = "Invalid xquare side";
  const std::string inv_coords = "Invalid coordinates";
  const std::string inv_scale_fac = "Invalid scale factor";
  constexpr double two = 2.0;

  Xquare::Xquare(double side, point_t center):
    side_(side),
    pos_(center)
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
    return side_ * side_;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    const double diagonal = side_ * std::sqrt(two);
    return rectangle_t{diagonal, diagonal, pos_};
  }

  void Xquare::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(inv_coords);
    }
    pos_.x += dx;
    pos_.y += dy;
  }

  void Xquare::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(inv_coords);
    }
    pos_ = center;
  }

  void Xquare::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(inv_scale_fac);
    }
    side_ *= k;
  }

  Xquare* Xquare::clone() const
  {
    return new Xquare(*this);
  }
}
