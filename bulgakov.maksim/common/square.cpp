#include "square.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  Square::Square(double side, point_t center):
    side_(side),
    center_(center)
  {
    if (!std::isfinite(side_) || side_ <= 0.0)
    {
      throw std::invalid_argument("Square side must be positive and finite");
    }
    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Square center must be finite");
    }
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return rectangle_t{side_, side_, center_};
  }

  void Square::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Square position must be finite");
    }
    center_ = position;
  }

  void Square::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy) ||
        !std::isfinite(center_.x + dx) || !std::isfinite(center_.y + dy))
    {
      throw std::invalid_argument("Square offset must be finite");
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Square::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0 || !std::isfinite(side_ * k))
    {
      throw std::invalid_argument("Scale must be positive and finite");
    }
    side_ *= k;
  }

  Shape *Square::clone() const
  {
    return new Square(*this);
  }
}
