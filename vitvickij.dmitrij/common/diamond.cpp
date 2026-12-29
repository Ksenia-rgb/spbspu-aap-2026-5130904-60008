#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

namespace vitvickij
{
  namespace
  {
    constexpr double zero = 0.0;
    constexpr double half = 0.5;

    void validatePositive(double value, const char* message)
    {
      if (!std::isfinite(value) || value <= zero)
      {
        throw std::invalid_argument(message);
      }
    }
  }

  Diamond::Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal):
    center_(center),
    horizontal_diagonal_(horizontal_diagonal),
    vertical_diagonal_(vertical_diagonal)
  {
    validatePositive(horizontal_diagonal_, "Diamond diagonal must be positive and finite");
    validatePositive(vertical_diagonal_, "Diamond diagonal must be positive and finite");

    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Diamond center must be finite");
    }
  }

  std::unique_ptr< Shape > Diamond::clone() const
  {
    return std::make_unique< Diamond >(*this);
  }

  double Diamond::getArea() const
  {
    return horizontal_diagonal_ * vertical_diagonal_ * half;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {horizontal_diagonal_, vertical_diagonal_, center_};
  }

  void Diamond::move(const point_t& point)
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

    horizontal_diagonal_ *= factor;
    vertical_diagonal_ *= factor;
  }
}
