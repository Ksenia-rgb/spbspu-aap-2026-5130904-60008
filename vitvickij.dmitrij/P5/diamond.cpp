#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  void validatePositive(double value, const char * message)
  {
    if (!std::isfinite(value) || value <= 0.0)
    {
      throw std::invalid_argument(message);
    }
  }
}

namespace dmitrij
{
  Diamond::Diamond(
      const point_t & center,
      double horizontalDiagonal,
      double verticalDiagonal):
    center_(center),
    horizontalDiagonal_(horizontalDiagonal),
    verticalDiagonal_(verticalDiagonal)
  {
    validatePositive(horizontalDiagonal_, "Diamond diagonal must be positive and finite");
    validatePositive(verticalDiagonal_, "Diamond diagonal must be positive and finite");
    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Diamond center must be finite");
    }
  }

  double Diamond::getArea() const
  {
    return horizontalDiagonal_ * verticalDiagonal_ / 2.0;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {horizontalDiagonal_, verticalDiagonal_, center_};
  }

  void Diamond::move(const point_t & point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("New center must be finite");
    }
    center_ = point;
  }

  void Diamond::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Move offset must be finite");
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Diamond::scale(double factor)
  {
    validatePositive(factor, "Scale factor must be positive and finite");
    horizontalDiagonal_ *= factor;
    verticalDiagonal_ *= factor;
  }
}
