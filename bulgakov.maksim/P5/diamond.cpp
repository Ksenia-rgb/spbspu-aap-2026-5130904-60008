#include "diamond.hpp"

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
  }

  Diamond::Diamond(double horizontalDiagonal, double verticalDiagonal, point_t center):
  horizontalDiagonal_(horizontalDiagonal),
  verticalDiagonal_(verticalDiagonal),
  center_(center)
  {
    requirePositive(horizontalDiagonal_, "Horizontal diagonal must be positive and finite");
    requirePositive(verticalDiagonal_, "Vertical diagonal must be positive and finite");
    requireFinitePoint(center_);
  }

  double Diamond::getArea() const
  {
    return horizontalDiagonal_ * verticalDiagonal_ / 2.0;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return rectangle_t{horizontalDiagonal_, verticalDiagonal_, center_};
  }

  void Diamond::move(point_t position)
  {
    requireFinitePoint(position);
    center_ = position;
  }

  void Diamond::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Diamond::scale(double k)
  {
    requirePositive(k, "Scale must be positive and finite");
    horizontalDiagonal_ *= k;
    verticalDiagonal_ *= k;
  }
}
