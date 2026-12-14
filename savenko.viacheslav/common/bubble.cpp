#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace savenko {
  Bubble::Bubble(double radius, point_t circle_center, point_t shape_center):
    radius_(radius),
    circle_center_(circle_center),
    shape_center_(shape_center)
  {
    if (!std::isfinite(radius) || radius <= 0.0) {
      throw std::invalid_argument("Radius must be positive and finite");
    }
    if (!std::isfinite(circle_center.x) || !std::isfinite(circle_center.y) || !std::isfinite(shape_center.x)
        || !std::isfinite(shape_center.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const double dx = shape_center.x - circle_center.x;
    const double dy = shape_center.y - circle_center.y;
    const double dist_sq = dx * dx + dy * dy;
    if (dist_sq == 0.0 || dist_sq >= radius * radius) {
      throw std::invalid_argument("Shape center must be strictly inside the circle and not equal to circle center");
    }
  }

  Shape * Bubble::clone() const
  {
    return new Bubble(*this);
  }

  double Bubble::getArea() const
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    constexpr double TWO = 2.0;
    return rectangle_t{TWO * radius_, TWO * radius_, circle_center_};
  }

  void Bubble::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const double dx = position.x - shape_center_.x;
    const double dy = position.y - shape_center_.y;
    shape_center_ = position;
    circle_center_.x += dx;
    circle_center_.y += dy;
  }

  void Bubble::move(double dx, double dy)
  {
    move(point_t{shape_center_.x + dx, shape_center_.y + dy});
  }

  void Bubble::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0) {
      throw std::invalid_argument("Scale must be positive and finite");
    }
    radius_ *= k;
    circle_center_.x = shape_center_.x + k * (circle_center_.x - shape_center_.x);
    circle_center_.y = shape_center_.y + k * (circle_center_.y - shape_center_.y);
  }
}
