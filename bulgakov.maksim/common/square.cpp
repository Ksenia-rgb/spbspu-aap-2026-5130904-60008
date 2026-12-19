#include "square.hpp"
#include "shape-utils.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov {
Square::Square(double side, point_t center) : side_(side), center_(center) {
  requirePositive(side_, "Square side must be positive and finite");
  requirePoint(center_);
}

double Square::getArea() const { return side_ * side_; }

rectangle_t Square::getFrameRect() const {
  return rectangle_t{side_, side_, center_};
}

void Square::move(point_t position) {
  requirePoint(position);
  center_ = position;
}

void Square::move(double dx, double dy) {
  if (!std::isfinite(dx) || !std::isfinite(dy) ||
      !std::isfinite(center_.x + dx) || !std::isfinite(center_.y + dy)) {
    throw std::invalid_argument("Square offset must be finite");
  }
  center_.x += dx;
  center_.y += dy;
}

void Square::scale(double k) {
  requirePositive(k, "Scale must be positive and finite");
  requirePositive(side_ * k, "Scale must be positive and finite");
  side_ *= k;
}

Shape *Square::clone() const { return new Square(*this); }
} // namespace bulgakov
