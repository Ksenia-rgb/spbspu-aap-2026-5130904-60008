#ifndef SHAPE_OUTPUT_CPP
#define SHAPE_OUTPUT_CPP

#include "shape-output.hpp"

#include <algorithm>
#include <cstddef>
#include <ostream>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace hedeya
{
  namespace
  {
    constexpr double HALF = 0.5;
  }
}

void hedeya::printFrameRect(std::ostream& out, const rectangle_t& frame)
{
  out << "[pos: (" << frame.pos.x << ", " << frame.pos.y << "), width: " << frame.width << ", height: " << frame.height
      << "]";
}

void hedeya::printShape(std::ostream& out, const Shape& shape)
{
  out << "area = " << shape.getArea() << ", frame = ";
  printFrameRect(out, shape.getFrameRect());
}

void hedeya::printShapes(std::ostream& out, Shape* const* shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    out << i + 1 << ". ";
    printShape(out, *shapes[i]);
    out << "\n";
  }
}

double hedeya::getTotalArea(Shape* const* shapes, std::size_t count)
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    total_area += shapes[i]->getArea();
  }
  return total_area;
}

hedeya::rectangle_t hedeya::getOverallFrameRect(Shape* const* shapes, std::size_t count)
{
  if (count == 0)
  {
    return rectangle_t{0.0, 0.0, {0.0, 0.0}};
  }

  const rectangle_t first_frame = shapes[0]->getFrameRect();
  double min_x = first_frame.pos.x - first_frame.width * HALF;
  double max_x = first_frame.pos.x + first_frame.width * HALF;
  double min_y = first_frame.pos.y - first_frame.height * HALF;
  double max_y = first_frame.pos.y + first_frame.height * HALF;

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    min_x = std::min(min_x, frame.pos.x - frame.width * HALF);
    max_x = std::max(max_x, frame.pos.x + frame.width * HALF);
    min_y = std::min(min_y, frame.pos.y - frame.height * HALF);
    max_y = std::max(max_y, frame.pos.y + frame.height * HALF);
  }

  const point_t center{(min_x + max_x) * HALF, (min_y + max_y) * HALF};
  return rectangle_t{max_x - min_x, max_y - min_y, center};
}

#endif
