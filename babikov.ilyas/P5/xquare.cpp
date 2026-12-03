#include <cmath>
#include <stdexcept>

#include "xquare.hpp"

namespace babikov
{
  Xquare::Xquare(double side, const point_t& center):
    data_{side, center}
  {
    if (!std::isfinite(side) || side <= 0.0)
    {
      throw std::invalid_argument("Invalid xquare side");
    }

    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Invalid xquare coordinates");
    }
  }

  double Xquare::getArea() const
  {
    return data_.side * data_.side;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    const double diagonal = data_.side * std::sqrt(2.0);

    return {diagonal, diagonal, data_.pos};
  }

  void Xquare::move(const point_t& position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Invalid destination point");
    }

    data_.pos = position;
  }

  void Xquare::move(double dx, double dy)
  {
    const double newX = data_.pos.x + dx;
    const double newY = data_.pos.y + dy;

    if (!std::isfinite(dx) || !std::isfinite(dy) ||
        !std::isfinite(newX) || !std::isfinite(newY))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    data_.pos = {newX, newY};
  }

  void Xquare::scale(double coefficient)
  {
    const double newSide = data_.side * coefficient;

    if (!std::isfinite(coefficient) || coefficient <= 0.0 ||
        !std::isfinite(newSide))
    {
      throw std::invalid_argument("Invalid xquare scale coefficient");
    }

    data_.side = newSide;
  }
}
