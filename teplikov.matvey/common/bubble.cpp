#include "bubble.hpp"

#include <cmath>
#include <stdexcept>

teplikov::Bubble::Bubble(const point_t& circle_center, double radius, const point_t& pos):
  circle_(circle_center, radius),
  pos_(pos),
  offset_{circle_center.x - pos.x, circle_center.y - pos.y}
{
  const double distance = std::hypot(offset_.x, offset_.y);
  if (!(distance < radius) || (distance == 0.0))
  {
    throw std::invalid_argument("Bubble center must be strictly inside the disk and off its center.");
  }
}

double teplikov::Bubble::getArea() const
{
  return circle_.getArea();
}

teplikov::rectangle_t teplikov::Bubble::getFrameRect() const
{
  return circle_.getFrameRect();
}

void teplikov::Bubble::move(const point_t& pos)
{
  circle_.move({pos.x + offset_.x, pos.y + offset_.y});
  pos_ = pos;
}

void teplikov::Bubble::move(double dx, double dy)
{
  move({pos_.x + dx, pos_.y + dy});
}

void teplikov::Bubble::scale(double factor)
{
  const point_t offset{offset_.x * factor, offset_.y * factor};
  Circle scaled = circle_;
  scaled.scale(factor);
  if ((offset.x == 0.0) && (offset.y == 0.0))
  {
    throw std::overflow_error("Scaled bubble offset is outside the representable range.");
  }
  scaled.move({pos_.x + offset.x, pos_.y + offset.y});
  circle_ = scaled;
  offset_ = offset;
}

std::unique_ptr< teplikov::Shape > teplikov::Bubble::clone() const
{
  return std::unique_ptr< Shape >(new Bubble(*this));
}
