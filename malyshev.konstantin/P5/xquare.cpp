#include "xquare.h"
#include <cmath>
#include <stdexcept>

namespace malyshev
{
  Xquare::Xquare(double side, const point_t center):
    side_(side),
    center_(center)
  {
    if (side_ <= 0.0 || !std::isfinite(side_))
    {
      throw std::invalid_argument("Square must be positive and finite");
    }
    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
  }

  double Xquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    double diag = side_ * std::sqrt(2.0);
    return {diag, diag, center_};
  }

  void Xquare::move(const point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
    center_ = position;
  }

  void Xquare::move(double dx, double dy)
  {
    move(point_t{center_.x + dx, center_.y + dy});
  }

  void Xquare::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale must be positive and finite");
    }
    side_ *= k;
  }
}

