#include <stdexcept>
#include <cmath>

#include "circle.hpp"

namespace ajdarbekov
{
  const char* const INVALID_RADIUS = "Invalid radius of circle";
  const char* const INVALID_COORDINATES = "Invalid coordinates of circle";
  const char* const INVALID_PARAMETER = "Invalid parameter of scale";
  const double PI = std::acos(-1.0);
  const double TWO = 2.0;

  Circle::Circle(double radius, point_t center):
    data_{radius, center}
  {
    if (!std::isfinite(radius) || radius <= 0.0)
    {
      throw std::invalid_argument(INVALID_RADIUS);
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
    }
  }

  double Circle::getArea() const
  {
    return data_.radius * data_.radius * PI;
  }

  rectangle_t Circle::getFrameRect() const
  {
    const double SIDE_OF_FRAME = data_.radius * TWO;
    return rectangle_t{SIDE_OF_FRAME, SIDE_OF_FRAME, data_.pos};
  }

  void Circle::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
    }

    data_.pos = center;
  }

  void Circle::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
    }

    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Circle::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(INVALID_PARAMETER);
    }

    data_.radius *= k;
  }

  Shape* Circle::clone() const
  {
    return new Circle(*this);
  }
}
