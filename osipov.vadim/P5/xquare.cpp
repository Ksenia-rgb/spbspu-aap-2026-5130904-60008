
#include "xquare.hpp"
#include <cmath>
#include <stdexcept>

shapes::Xquare::Xquare(double side, const point_t& pos):
  side_(side),
  pos_(pos)
{
  if (side_ <= 0.0)
  {
    throw std::invalid_argument("argument error");
  }
}

double shapes::Xquare::getArea() const
{
  return side_ * side_;
}

shapes::rectangle_t shapes::Xquare::getFrameRect() const
{
  const double sqrtArg = 2.0;
  const double diagonal = side_ * std::sqrt(sqrtArg);
  return {diagonal, diagonal, pos_};
}

void shapes::Xquare::move(const point_t& pos)
{
  pos_ = pos;
}

void shapes::Xquare::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void shapes::Xquare::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Coefficient must be positive");
  }
  side_ *= coefficient;
}
