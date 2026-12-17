#include "shape-utils.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

void bakoz::detail::requirePositive(double value, const char *message)
{
  if (!std::isfinite(value) || value <= 0.0)
  {
    throw std::invalid_argument(message);
  }
}

void bakoz::detail::requirePoint(point_t point)
{
  if (!std::isfinite(point.x) || !std::isfinite(point.y))
  {
    throw std::invalid_argument("coordinates must be finite");
  }
}

bakoz::rectangle_t bakoz::getTotalFrame(const Shape *const shapes[], std::size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("cannot frame an empty collection");
  }
  constexpr double half_divisor = 2.0;
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - (first.width / half_divisor);
  double right = first.pos.x + (first.width / half_divisor);
  double bottom = first.pos.y - (first.height / half_divisor);
  double top = first.pos.y + (first.height / half_divisor);

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double current_left = frame.pos.x - (frame.width / half_divisor);
    const double current_right = frame.pos.x + (frame.width / half_divisor);
    const double current_bottom = frame.pos.y - (frame.height / half_divisor);
    const double current_top = frame.pos.y + (frame.height / half_divisor);

    if (current_left < left)
    {
      left = current_left;
    }
    if (current_right > right)
    {
      right = current_right;
    }
    if (current_bottom < bottom)
    {
      bottom = current_bottom;
    }
    if (current_top > top)
    {
      top = current_top;
    }
  }

  return rectangle_t{right - left, top - bottom, point_t{(left + right) / half_divisor, (bottom + top) / half_divisor}};
}

void bakoz::scaleAbout(Shape &shape, point_t pivot, double k)
{
  detail::requirePoint(pivot);
  detail::requirePositive(k, "scale must be positive and finite");

  const point_t before = shape.getFrameRect().pos;
  const point_t target{pivot.x + (k * (before.x - pivot.x)), pivot.y + (k * (before.y - pivot.y))};
  detail::requirePoint(target);

  shape.scale(k);
  const point_t after = shape.getFrameRect().pos;
  shape.move(target.x - after.x, target.y - after.y);
}

void bakoz::scaleAll(Shape *shapes[], std::size_t count, point_t pivot, double k)
{
  detail::requirePoint(pivot);
  detail::requirePositive(k, "scale must be positive and finite");

  for (std::size_t i = 0; i < count; ++i)
  {
    scaleAbout(*shapes[i], pivot, k);
  }
}

void bakoz::printFrame(rectangle_t frame)
{
  std::cout << '(' << frame.width << ", " << frame.height << ", ";
  std::cout << frame.pos.x << ", " << frame.pos.y << ')';
}

void bakoz::printShapes(const Shape *const shapes[], std::size_t count)
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    total_area += area;
    std::cout << i + 1 << ": area=" << area << " frame=";
    printFrame(shapes[i]->getFrameRect());
    std::cout << '\n';
  }
  std::cout << "TOTAL area=" << total_area << " frame=";
  printFrame(getTotalFrame(shapes, count));
  std::cout << '\n';
}
