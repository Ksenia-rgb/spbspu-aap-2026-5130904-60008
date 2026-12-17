#include "quare.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  namespace
  {
    void requirePositive(double value, const char *message)
    {
      if (!std::isfinite(value) || value <= 0.0)
      {
        throw std::invalid_argument(message);
      }
    }

    void requireFinitePoint(point_t point)
    {
      if (!std::isfinite(point.x) || !std::isfinite(point.y))
      {
        throw std::invalid_argument("Coordinates must be finite");
      }
    }

    Quare::Quare(double side, point_t center):
    side_(side),
    center_(center)
    {
      requirePositive(side_, "Side must be positive and finite");
      requireFinitePoint(center_);
    }

    double Quare::getArea() const
    {
      return side_ * side_;
    }

    rectangle_t Quare::getFrameRect() const
    {
      return rectangle_t{side_, side_, center_};
    }

    void Quare::move(point_t position)
    {
      requireFinitePoint(position);
      center_ = position;
    }

    void Quare::move(double dx, double dy)
    {
      center_.x += dx;
      center_.y += dy;
    }

    void Quare::scale(double k)
    {
      requirePositive(k, "Scale must be positive and finite");
      side_ *= k;
    }
  }
}
