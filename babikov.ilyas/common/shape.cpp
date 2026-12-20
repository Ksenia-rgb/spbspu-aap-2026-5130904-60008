#include <cmath>
#include <stdexcept>

#include "shape.hpp"

namespace babikov
{
  double Shape::getArea() const
  {
    return doGetArea();
  }

  rectangle_t Shape::getFrameRect() const
  {
    return doGetFrameRect();
  }

  void Shape::move(const point_t& position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Invalid destination point");
    }

    doMove(position);
  }

  void Shape::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    doMove(dx, dy);
  }

  void Shape::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    doScale(coefficient);
  }
}
