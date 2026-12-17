#include <cmath>
#include <stdexcept>

#include "xquare.hpp"
namespace kilyan
{
  Xquare::Xquare(double side, const point_t& center):
    side_(side),
    center_(center)
  {
    if (side <= 0.0 || !std::isfinite(side) || !std::isfinite(side * side) || !std::isfinite(side * std::sqrt(2))
        || !std::isfinite(center.x) || !std::isfinite(center.y))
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
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid position");
    }
    center_ = pos;
  }

  void Xquare::move(double dx, double dy)
  {
    const double nx = center_.x + dx;
    const double ny = center_.y + dy;
    if (!std::isfinite(dx) || !std::isfinite(dy) || !std::isfinite(nx) || !std::isfinite(ny))
    {
      throw std::invalid_argument("Position overflow");
    }
    center_.x = nx;
    center_.y = ny;
  }

  void Xquare::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    const double new_side = side_ * k;
    const double new_diag = new_side * std::sqrt(2);
    const double new_area = new_side * new_side;
    if (new_side <= 0.0 || !std::isfinite(new_side) || !std::isfinite(new_diag) || !std::isfinite(new_area))
    {
      throw std::invalid_argument("Xquare scale overflow");
    }
    side_ = new_side;
  }

  Shape* Xquare::clone() const
  {
    return new Xquare(*this);
  }
}
