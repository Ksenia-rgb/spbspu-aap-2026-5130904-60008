#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace savenko {
  Bubble::Bubble(double radius, point_t circle_center_, point_t shape_center_):
    radius_(radius),
    circle_center__(circle_center_),
    shapeCenter_(shape_center_)
  {
    if (!std::isfinite(radius) || radius <= 0.0) {
      throw std::invalid_argument("Radius must be positive and finite");
    }
    if (!std::isfinite(circle_center_.x) || !std::isfinite(circle_center_.y) || !std::isfinite(shape_center_.x)
        || !std::isfinite(shape_center_.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const double dx = shape_center_.x - circle_center_.x;
    const double dy = shape_center_.y - circle_center_.y;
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
    constexpr double TWO = 2.0;
    return rectangle_t{TWO * radius_, TWO * radius_, circle_center__};
  }

  void Bubble::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const double dx = position.x - shapeCenter_.x;
    const double dy = position.y - shapeCenter_.y;
    shapeCenter_ = position;
    circle_center__.x += dx;
    circle_center__.y += dy;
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
    circle_center__.x = shapeCenter_.x + k * (circle_center__.x - shapeCenter_.x);
    circle_center__.y = shapeCenter_.y + k * (circle_center__.y - shapeCenter_.y);
  }
}
