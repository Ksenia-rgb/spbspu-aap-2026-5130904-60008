#include "ring.hpp"
#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  Ring::Ring(double outerRadius, double innerRadius, point_t center):
    outerRadius_(outerRadius),
    innerRadius_(innerRadius),
    center_(center)
  {
    if (!std::isfinite(outerRadius) || outerRadius <= 0.0)
    {
      throw std::invalid_argument("Outer radius must be positive and finite");
    }
    if (!std::isfinite(innerRadius) || innerRadius <= 0.0)
    {
      throw std::invalid_argument("Inner radius must be positive and finite");
    }
    if (innerRadius >= outerRadius)
    {
      throw std::invalid_argument("Inner radius must be strictly less than outer radius");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Center coordinates must be finite");
    }
  }

  double Ring::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    return rectangle_t{2.0 * outerRadius_, 2.0 * outerRadius_, center_};
  }

  void Ring::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
    center_ = position;
  }

  void Ring::move(double dx, double dy)
  {
    move(point_t{center_.x + dx, center_.y + dy});
  }

  void Ring::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive and finite");
    }
    outerRadius_ *= k;
    innerRadius_ *= k;
  }
}
