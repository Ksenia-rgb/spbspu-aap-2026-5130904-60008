#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  namespace
  {
    constexpr double kTwo = 2.0;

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

    Diamond::Diamond(double horizontal_diagonal, double vertical_diagonal, point_t center):
    horizontal_diagonal_(horizontal_diagonal),
    vertical_diagonal_(vertical_diagonal),
    center_(center)
    {
      requirePositive(horizontal_diagonal_, "Horizontal diagonal must be positive and finite");
      requirePositive(vertical_diagonal_, "Vertical diagonal must be positive and finite");
      requireFinitePoint(center_);
    }

    double Diamond::getArea() const
    {
      return horizontal_diagonal_ * vertical_diagonal_ / kTwo;
    }

    rectangle_t Diamond::getFrameRect() const
    {
      return rectangle_t{horizontal_diagonal_, vertical_diagonal_, center_};
    }

    void Diamond::move(point_t position)
    {
      requireFinitePoint(position);
      center_ = position;
    }

    void Diamond::move(double dx, double dy)
    {
      if (!std::isfinite(dx) || !std::isfinite(dy))
      {
        throw std::invalid_argument("Offset must be finite");
      }
      const point_t next{center_.x + dx, center_.y + dy};
      requireFinitePoint(next);
      center_ = next;
    }

    void Diamond::scale(double k)
    {
      requirePositive(k, "Scale must be positive and finite");
      requirePositive(horizontal_diagonal_ * k, "Scaled horizontal diagonal must be finite");
      requirePositive(vertical_diagonal_ * k, "Scaled vertical diagonal must be finite");
      horizontal_diagonal_ *= k;
      vertical_diagonal_ *= k;
    }

    Shape *Diamond::clone() const
    {
      return new Diamond(*this);
    }
