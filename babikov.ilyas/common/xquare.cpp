#include <cmath>
#include <stdexcept>

#include "xquare.hpp"

namespace babikov
{
  Xquare::Xquare(double side, const point_t& center)
  {
    if (!std::isfinite(side) || side <= 0.0)
    {
      throw std::invalid_argument("Invalid xquare side");
    }

    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Invalid xquare coordinates");
    }

    data_ = {side, center};
  }

  Shape* Xquare::clone() const
  {
    return new Xquare(*this);
  }

  double Xquare::doGetArea() const
  {
    return data_.side * data_.side;
  }

  rectangle_t Xquare::doGetFrameRect() const
  {
    const double diagonal = data_.side * std::sqrt(2.0);

    return {diagonal, diagonal, data_.pos};
  }

  void Xquare::doMove(const point_t& position)
  {
    data_.pos = position;
  }

  void Xquare::doMove(double dx, double dy)
  {
    const double new_x = data_.pos.x + dx;
    const double new_y = data_.pos.y + dy;

    if (!std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    data_.pos = {new_x, new_y};
  }

  void Xquare::doScale(double coefficient)
  {
    const double new_side = data_.side * coefficient;

    if (!std::isfinite(new_side))
    {
      throw std::invalid_argument("Invalid xquare scale coefficient");
    }

    data_.side = new_side;
  }
}

