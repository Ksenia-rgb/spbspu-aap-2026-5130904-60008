#include <common/xquare.hpp>
#include <cmath>
#include <stdexcept>

namespace malyshev
{
  Xquare::Xquare(double side, point_t center):
    side_(side),
    center_(center)
  {
    if (side_ <= 0.0 || !std::isfinite(side_))
    {
      throw std::invalid_argument("Square must be positive and finite");
    }
    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
  }

  double Xquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    constexpr double two = 2.0;
    const double diag = side_ * std::sqrt(two);
    return {diag, diag, center_};
  }

  void Xquare::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
    center_ = position;
  }

  void Xquare::move(double dx, double dy)
  {
    move(point_t{center_.x + dx, center_.y + dy});
  }

  void Xquare::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale must be positive and finite");
    }

    const double new_side = side_ * k;

    if (!std::isfinite(new_side))
    {
      throw std::invalid_argument("Resulting square side must be finite");
    }

    side_ = new_side;
  }

  Shape *Xquare::clone() const
  {
    return new Xquare(*this);
  }
}

