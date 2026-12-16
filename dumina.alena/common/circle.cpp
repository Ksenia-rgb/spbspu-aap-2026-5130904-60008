#include "circle.hpp"

#include <cmath>
#include <stdexcept>
#include <string>

#include "constants.hpp"

namespace dumina
{
  namespace
  {
    const std::string ERROR_CIRCLE_CENTER = "Circle: center must be finite";
    const std::string ERROR_CIRCLE_RADIUS = "Circle: radius must be finite and  positive";
    const std::string ERROR_SCALE_FACTOR = "Circle: scale factor must be finite and  positive";
    bool isPositiveFinite(double value)
    {
      return std::isfinite(value) && value > 0.0;
    }

    bool isFinitePoint(const point_t& point)
    {
      return std::isfinite(point.x) && std::isfinite(point.y);
    }
  }

  Circle::Circle(const point_t& center, double radius):
    center_(center),
    radius_(radius)
  {
    if (!isFinitePoint(center))
    {
      throw std::invalid_argument(ERROR_CIRCLE_CENTER);
    }
    if (!isPositiveFinite(radius))
    {
      throw std::invalid_argument(ERROR_CIRCLE_RADIUS);
    }
  }

  double Circle::getArea() const
  {
    return PI * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    const double diameter = radius_ * DIAMETER_FACTOR;
    return {diameter, diameter, center_};
  }

  void Circle::move(const point_t& point)
  {
    center_ = point;
  }

  void Circle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Circle::scale(double factor)
  {
    if (!isPositiveFinite(factor))
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    radius_ *= factor;
  }
  Shape* Circle::clone() const
  {
    return new Circle(*this);
  }

}
