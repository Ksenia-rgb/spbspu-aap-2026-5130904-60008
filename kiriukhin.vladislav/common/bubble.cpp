#include <bubble.hpp>

#include <stdexcept>

namespace kiriukhin {
  Bubble::Bubble(const point_t pos, const point_t circle, const double radius):
    pos_(pos),
    circle_(circle),
    radius_(radius)
  {
    const double dx = circle_.x - pos_.x;
    const double dy = circle_.y - pos_.y;
    const double dist = dx * dx + dy * dy;
    if (radius_ <= 0 || dist <= 0 || dist >= radius_ * radius_) {
      throw std::invalid_argument("Bubble center must be inside the circle and differ from its center");
    }
  }

  std::unique_ptr< Shape > Bubble::clone() const
  {
    return std::make_unique< Bubble >(*this);
  }

  double Bubble::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {radius_ + radius_, radius_ + radius_, circle_};
  }

  void Bubble::move(const point_t p)
  {
    circle_.x += p.x - pos_.x;
    circle_.y += p.y - pos_.y;
    pos_ = p;
  }

  void Bubble::move(const double dx, const double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    circle_.x += dx;
    circle_.y += dy;
  }

  void Bubble::scale(const double k)
  {
    if (k <= 0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    radius_ *= k;
    circle_.x = pos_.x + (circle_.x - pos_.x) * k;
    circle_.y = pos_.y + (circle_.y - pos_.y) * k;
  }
}
