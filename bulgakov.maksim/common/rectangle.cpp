#include "rectangle.hpp"
#include "shape-utils.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov {
Rectangle::Rectangle(double width, double height, point_t center)
    : width_(width), height_(height), center_(center) {
  requirePositive(width_, "Rectangle dimensions must be positive and finite");
  requirePositive(height_, "Rectangle dimensions must be positive and finite");
  requirePoint(center_);
}

double Rectangle::getArea() const { return width_ * height_; }

rectangle_t Rectangle::getFrameRect() const {
  return rectangle_t{width_, height_, center_};
}

void Rectangle::move(point_t point) {
  requirePoint(point);
  center_ = point;
}

void Rectangle::move(double dx, double dy) {
  if (!std::isfinite(dx) || !std::isfinite(dy) ||
      !std::isfinite(center_.x + dx) || !std::isfinite(center_.y + dy)) {
    throw std::invalid_argument("Rectangle offset must be finite");
  }
  center_.x += dx;
  center_.y += dy;
}

void Rectangle::scale(double coefficient) {
  requirePositive(coefficient, "Scale coefficient must be positive and finite");
  requirePositive(width_ * coefficient,
                  "Scale coefficient must be positive and finite");
  requirePositive(height_ * coefficient,
                  "Scale coefficient must be positive and finite");
  width_ *= coefficient;
  height_ *= coefficient;
}

Shape *Rectangle::clone() const { return new Rectangle(*this); }
} // namespace bulgakov
