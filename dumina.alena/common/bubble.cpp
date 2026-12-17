#include "bubble.hpp"

#include <cmath>
#include <stdexcept>
#include <string>

#include "constants.hpp"

namespace dumina
{
  namespace
  {
    const std::string ERROR_BUBBLE_POINTS = "Bubble: center points must be finite";
    const std::string ERROR_BUBBLE_RADIUS = "Bubble: radius must be finite and positive";
    const std::string ERROR_BUBBLE_POS = "Bubble: center must be inside the circle and differ from its center";
    const std::string ERROR_SCALE_FACTOR = "Bubble: scale factor must be finite and positive";

    bool isPositiveFinite(double value)
    {
      return std::isfinite(value) && value > 0.0;
    }

    bool isFinitePoint(const point_t& point)
    {
      return std::isfinite(point.x) && std::isfinite(point.y);
    }
  }

  Bubble::Bubble(const point_t& circle_center, double radius, const point_t& pos):
    pos_(pos),
    circle_center_(circle_center),
    radius_(radius)
  {
    if (!isFinitePoint(circle_center) || !isFinitePoint(pos))
    {
      throw std::invalid_argument(ERROR_BUBBLE_POINTS);
    }
    if (!isPositiveFinite(radius))
    {
      throw std::invalid_argument(ERROR_BUBBLE_RADIUS);
    }
    const double dx = pos.x - circle_center.x;
    const double dy = pos.y - circle_center.y;
    const double distanceSquared = dx * dx + dy * dy;
    if (!(distanceSquared > 0.0 && distanceSquared < radius * radius))
    {
      throw std::invalid_argument(ERROR_BUBBLE_POS);
    }
  }

  double Bubble::getArea() const
  {
    return PI * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    const double diameter = radius_ * DIAMETER_FACTOR;
    return {diameter, diameter, circle_center_};
  }

  void Bubble::move(const point_t& point)
  {
    move(point.x - pos_.x, point.y - pos_.y);
  }

  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    circle_center_.x += dx;
    circle_center_.y += dy;
  }

  void Bubble::scale(double factor)
  {
    if (!isPositiveFinite(factor))
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    circle_center_.x = pos_.x + (circle_center_.x - pos_.x) * factor;
    circle_center_.y = pos_.y + (circle_center_.y - pos_.y) * factor;
    radius_ *= factor;
  }
  Shape* Bubble::clone() const
  {
    return new Bubble(*this);
  }

}
