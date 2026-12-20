#include "square.hpp"

#include <cmath>
#include <stdexcept>

namespace vitvickij
{
  namespace
  {
    constexpr double zero = 0.0;

    void validatePositive(double value, const char* message)
    {
      if (!std::isfinite(value) || value <= zero)
      {
        throw std::invalid_argument(message);
      }
    }
  }

  Square::Square(const point_t& center, double side):
    center_(center),
    side_(side)
  {
    validatePositive(side_, "Square side must be positive and finite");

    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Square center must be finite");
    }
  }

  std::unique_ptr< Shape > Square::clone() const
  {
    return std::make_unique< Square >(*this);
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return {side_, side_, center_};
  }

  void Square::move(const point_t& point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("New center must be finite");
    }

    center_ = point;
  }

  void Square::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Move offset must be finite");
    }

    center_.x += dx;
    center_.y += dy;
  }

  void Square::scale(double factor)
  {
    validatePositive(factor, "Scale factor must be positive and finite");

    side_ *= factor;
  }
}
