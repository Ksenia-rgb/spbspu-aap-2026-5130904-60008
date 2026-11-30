#include <cmath>
#include <stdexcept>

#include "xquare.hpp"
namespace kilyan
{
  Xquare::Xquare(double side, const point_t& center):
    side_(side),
    center_(center)
  {
    if (side <= 0.0 || !std::isfinite(side))
    {
      throw std::invalid_argument("Invalid xquare side");
    }
  }

  double Xquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    const double diag = side_ * std::sqrt(2);
    return {diag, diag, center_};
  }

  void Xquare::move(const point_t& pos)
  {
    center_ = pos;
  }

  void Xquare::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Xquare::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    side_ *= k;
  }
}
