#include "composite-shape.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

std::unique_ptr< teplikov::Shape > teplikov::CompositeShape::clone() const
{
  return std::unique_ptr< Shape >(new CompositeShape(*this));
}

double teplikov::CompositeShape::getArea() const
{
  double result = 0.0;
  for (std::size_t index = 0; index < size(); ++index)
  {
    result += at(index).getArea();
  }
  return result;
}

teplikov::rectangle_t teplikov::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  const double half = 0.5;
  const rectangle_t first_frame = first().getFrameRect();
  double left = first_frame.pos.x - half * first_frame.width;
  double right = first_frame.pos.x + half * first_frame.width;
  double bottom = first_frame.pos.y - half * first_frame.height;
  double top = first_frame.pos.y + half * first_frame.height;
  for (std::size_t index = 1; index < size(); ++index)
  {
    const rectangle_t frame = at(index).getFrameRect();
    left = std::min(left, frame.pos.x - half * frame.width);
    right = std::max(right, frame.pos.x + half * frame.width);
    bottom = std::min(bottom, frame.pos.y - half * frame.height);
    top = std::max(top, frame.pos.y + half * frame.height);
  }
  return {right - left, top - bottom, {half * left + half * right, half * bottom + half * top}};
}

void teplikov::CompositeShape::move(const point_t& pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void teplikov::CompositeShape::move(double dx, double dy)
{
  for (std::size_t index = 0; index < size(); ++index)
  {
    bool seen = false;
    for (std::size_t previous = 0; previous < index; ++previous)
    {
      seen = seen || (&at(previous) == &at(index));
    }
    if (!seen)
    {
      at(index).move(dx, dy);
    }
  }
}

void teplikov::CompositeShape::scale(double factor)
{
  if (!std::isfinite(factor) || (factor <= 0.0))
  {
    throw std::invalid_argument("Scale factor must be finite and positive");
  }
  if (empty())
  {
    return;
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t index = 0; index < size(); ++index)
  {
    Shape& shape = at(index);
    bool seen = false;
    for (std::size_t previous = 0; previous < index; ++previous)
    {
      seen = seen || (&at(previous) == &shape);
    }
    if (seen)
    {
      continue;
    }
    const point_t before = shape.getFrameRect().pos;
    const point_t target{center.x + factor * (before.x - center.x), center.y + factor * (before.y - center.y)};
    shape.scale(factor);
    const point_t after = shape.getFrameRect().pos;
    shape.move(target.x - after.x, target.y - after.y);
  }
}
