#include "circle.hpp"
#include <cmath>
#include <stdexcept>

namespace savenko {
  Circle::Circle(double radius, point_t center):
    radius_(radius),
    center_(center)
  {
    if (!std::isfinite(radius) || radius <= 0.0) {
      throw std::invalid_argument("Radius must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
  }

  Shape * Circle::clone() const
  {
    return new Circle(*this);
  }

  double Circle::getArea() const
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    constexpr double TWO = 2.0;
    return rectangle_t{TWO * radius_, TWO * radius_, center_};
  }

  void Circle::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
    center_ = position;
  }

  void Circle::move(double dx, double dy)
  {
    move(point_t{center_.x + dx, center_.y + dy});
  }

  void Circle::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0) {
      throw std::invalid_argument("Scale must be positive and finite");
    }
    radius_ *= k;
  }
}
