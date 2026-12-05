#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  Ellipse::Ellipse(double radiusX, double radiusY, point_t center):
    radiusX_(radiusX),
    radiusY_(radiusY),
    center_(center)
  {
    if (!std::isfinite(radiusX) || radiusX <= 0.0)
    {
      throw std::invalid_argument("Radius X must be positive and finite");
    }
    if (!std::isfinite(radiusY) || radiusY <= 0.0)
    {
      throw std::invalid_argument("Radius Y must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Center coordinates must be finite");
    }
  }

  double Ellipse::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * radiusX_ * radiusY_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return rectangle_t{2.0 * radiusX_, 2.0 * radiusY_, center_};
  }

  void Ellipse::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
    center_ = position;
  }

  void Ellipse::move(double dx, double dy)
  {
    move(point_t{center_.x + dx, center_.y + dy});
  }

  void Ellipse::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive and finite");
    }
    radiusX_ *= k;
    radiusY_ *= k;
  }
}
