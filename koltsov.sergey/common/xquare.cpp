
#include "xquare.hpp"

#include <cmath>
#include <stdexcept>

koltsov::Xquare::Xquare(double side, koltsov::point_t center):
  data_{side, center}
{
  if (!std::isfinite(side) || side <= 0.0)
  {
    throw std::invalid_argument("Side must be positive and finite");
  }

  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw std::invalid_argument("Coordinates must be finite");
  }
}

double koltsov::Xquare::getArea() const
{
  return data_.side * data_.side;
}

koltsov::rectangle_t koltsov::Xquare::getFrameRect() const
{
  const double FRAME_SIDE = data_.side * std::sqrt(2.0);

  return koltsov::rectangle_t{FRAME_SIDE, FRAME_SIDE, data_.pos};
}

void koltsov::Xquare::move(koltsov::point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw std::invalid_argument("Coordinates must be finite");
  }

  data_.pos = position;
}

void koltsov::Xquare::move(double dx, double dy)
{
  move(koltsov::point_t{data_.pos.x + dx, data_.pos.y + dy});
}

void koltsov::Xquare::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Scale must be positive and finite");
  }

  data_.side *= k;
}

koltsov::Shape* koltsov::Xquare::clone() const
{
  return new Xquare(*this);
}
