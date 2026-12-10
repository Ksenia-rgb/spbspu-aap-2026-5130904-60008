#include <stdexcept>
#include <cmath>

#include "bubble.hpp"

namespace ajdarbekov
{
  const char* const INVALID_RADIUS = "Invalid radius of circle";
  const char* const INVALID_COORDINATES = "Invalid coordinates of circle";
  const char* const INVALID_PARAMETER = "Invalid parameter of scale";
  const double PI = std::acos(-1.0);
  const double TWO = 2.0;

  Bubble::Bubble(double radius, point_t center):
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

    data_.center_of_circle = point_t{data_.pos.x + radius / TWO, data_.pos.y};
  }

  double Bubble::getArea() const
  {
    return data_.radius * data_.radius * PI;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    const double SIDE_OF_FRAME = data_.radius * TWO;
    return rectangle_t{SIDE_OF_FRAME, SIDE_OF_FRAME, data_.center_of_circle};
  }

  void Bubble::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
    }

    data_.pos = center;
    data_.center_of_circle = point_t{data_.pos.x + data_.radius / TWO, data_.pos.y};
  }

  void Bubble::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(INVALID_COORDINATES);
    }

    data_.pos.x += dx;
    data_.pos.y += dy;

    data_.center_of_circle.x += dx;
    data_.center_of_circle.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(INVALID_PARAMETER);
    }

    data_.center_of_circle.x = data_.pos.x + (data_.center_of_circle.x - data_.pos.x) * k;
    data_.center_of_circle.y = data_.pos.y + (data_.center_of_circle.y - data_.pos.y) * k;
    data_.radius *= k;
  }

  Shape* Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
