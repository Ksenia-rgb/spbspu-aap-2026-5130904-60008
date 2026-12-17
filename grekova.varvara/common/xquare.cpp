#include <cmath>
#include <stdexcept>
#include <string>

#include "xquare.hpp"
#include "constants.hpp"

namespace grekova
{
  const std::string ERROR_XQUARE_SIZE = "Invalid size parameters";
  const std::string ERROR_XQUARE_COORDS = "invalid coordinates";
  const std::string ERROR_SCALE_FACTOR = "Invalid scale factor";

  Xquare::Xquare(const point_t& center, double side):
    center_(center),
    side_(side)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(ERROR_XQUARE_COORDS);
    }
    if (!std::isfinite(side) || side <= 0.0)
    {
      throw std::invalid_argument(ERROR_XQUARE_SIZE);
    }
  }

  double Xquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    return rectangle_t{side_ * std::sqrt(TWO), side_ * std::sqrt(TWO), center_};
  }

  void Xquare::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(ERROR_XQUARE_COORDS);
    }
    center_ = center;
  }

  void Xquare::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(ERROR_XQUARE_COORDS);
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Xquare::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    side_ *= factor;
  }

  Shape* Xquare::clone() const
  {
    return new Xquare(*this);
  }
}
