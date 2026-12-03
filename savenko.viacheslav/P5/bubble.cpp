#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace savenko {
  Bubble::Bubble(double radius, point_t circleCenter, point_t shapeCenter):
    radius_(radius),
    circleCenter_(circleCenter),
    shapeCenter_(shapeCenter)
  {
    if (!std::isfinite(radius) || radius <= 0.0) {
      throw std::invalid_argument("Radius must be positive and finite");
    }
    if (!std::isfinite(circleCenter.x) || !std::isfinite(circleCenter.y) || !std::isfinite(shapeCenter.x)
        || !std::isfinite(shapeCenter.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const double dx = shapeCenter.x - circleCenter.x;
    const double dy = shapeCenter.y - circleCenter.y;
    const double distSq = dx * dx + dy * dy;
    if (distSq == 0.0 || distSq >= radius * radius) {
      throw std::invalid_argument("Shape center must be strictly inside the circle and not equal to circle center");
    }
  }

  double Bubble::getArea() const
  {
    constexpr double PI = 3.14;
    return PI * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return rectangle_t{2.0 * radius_, 2.0 * radius_, circleCenter_};
  }

  void Bubble::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const double dx = position.x - shapeCenter_.x;
    const double dy = position.y - shapeCenter_.y;
    shapeCenter_ = position;
    circleCenter_.x += dx;
    circleCenter_.y += dy;
  }

  void Bubble::move(double dx, double dy)
  {
    move(point_t{shapeCenter_.x + dx, shapeCenter_.y + dy});
  }

  void Bubble::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0) {
      throw std::invalid_argument("Scale must be positive and finite");
    }
    radius_ *= k;
    circleCenter_.x = shapeCenter_.x + k * (circleCenter_.x - shapeCenter_.x);
    circleCenter_.y = shapeCenter_.y + k * (circleCenter_.y - shapeCenter_.y);
  }
}
