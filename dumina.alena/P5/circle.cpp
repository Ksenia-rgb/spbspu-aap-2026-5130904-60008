#include "circle.hpp"

#include <stdexcept>
#include <string>

#include "constants.hpp"

namespace dumina
{
  namespace
  {
    const std::string ERROR_CIRCLE_RADIUS = "Circle: radius must be positive";
    const std::string ERROR_SCALE_FACTOR = "Circle: scale factor must be positive";
  }

  Circle::Circle(const point_t& center, double radius):
    center_(center),
    radius_(radius)
  {
    if (radius <= 0.0)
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
    if (factor <= 0.0)
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    radius_ *= factor;
  }

}
