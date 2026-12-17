#include "poly-composite-shape.hpp"
#include <cmath>
#include <stdexcept>

double bakoz::PolyCompositeShape::getArea() const
{
  double total = 0.0;
  const std::size_t count = size();
  for (std::size_t i = 0; i < count; ++i)
  {
    total += get(i).getArea();
  }
  return total;
}

bakoz::rectangle_t bakoz::PolyCompositeShape::getFrameRect() const
{
  const std::size_t count = size();
  if (count == 0)
  {
    return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
  }
  constexpr double half_divisor = 2.0;
  const rectangle_t first_frame = get(0).getFrameRect();
  double left = first_frame.pos.x - (first_frame.width / half_divisor);
  double right = first_frame.pos.x + (first_frame.width / half_divisor);
  double bottom = first_frame.pos.y - (first_frame.height / half_divisor);
  double top = first_frame.pos.y + (first_frame.height / half_divisor);

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = get(i).getFrameRect();
    const double cur_left = frame.pos.x - (frame.width / half_divisor);
    const double cur_right = frame.pos.x + (frame.width / half_divisor);
    const double cur_bottom = frame.pos.y - (frame.height / half_divisor);
    const double cur_top = frame.pos.y + (frame.height / half_divisor);

    if (cur_left < left)
    {
      left = cur_left;
    }
    if (cur_right > right)
    {
      right = cur_right;
    }
    if (cur_bottom < bottom)
    {
      bottom = cur_bottom;
    }
    if (cur_top > top)
    {
      top = cur_top;
    }
  }
  return rectangle_t{right - left, top - bottom, point_t{(left + right) / half_divisor, (bottom + top) / half_divisor}};
}

void bakoz::PolyCompositeShape::move(point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw std::invalid_argument("Coordinates must be finite");
  }
  const point_t center = getFrameRect().pos;
  move(position.x - center.x, position.y - center.y);
}

void bakoz::PolyCompositeShape::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy))
  {
    throw std::invalid_argument("Offset must be finite");
  }
  const std::size_t count = size();
  for (std::size_t i = 0; i < count; ++i)
  {
    get(i).move(dx, dy);
  }
}

void bakoz::PolyCompositeShape::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Scale must be positive and finite");
  }
  const point_t center = getFrameRect().pos;
  const std::size_t count = size();
  for (std::size_t i = 0; i < count; ++i)
  {
    Shape& item = get(i);
    const point_t item_before = item.getFrameRect().pos;
    const point_t target{center.x + (k * (item_before.x - center.x)), center.y + (k * (item_before.y - center.y))};
    item.scale(k);
    const point_t item_after = item.getFrameRect().pos;
    item.move(target.x - item_after.x, target.y - item_after.y);
  }
}

bakoz::Shape* bakoz::PolyCompositeShape::clone() const
{
  return new PolyCompositeShape(*this);
}
