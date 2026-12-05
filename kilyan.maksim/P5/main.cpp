#include <cctype>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "xquare.hpp"
namespace kilyan
{
  bool isFrameRepresentable(const rectangle_t& frame)
  {
    if (frame.width <= 0.0 || frame.height <= 0.0 || !std::isfinite(frame.width) || !std::isfinite(frame.height)
        || !std::isfinite(frame.pos.x) || !std::isfinite(frame.pos.y))
    {
      return false;
    }
    const double left = frame.pos.x - frame.width / 2;
    const double right = frame.pos.x + frame.width / 2;
    const double bottom = frame.pos.y - frame.height / 2;
    const double top = frame.pos.y + frame.height / 2;
    if (!std::isfinite(left) || !std::isfinite(right) || !std::isfinite(bottom) || !std::isfinite(top))
    {
      return false;
    }
    return left < frame.pos.x && frame.pos.x < right && bottom < frame.pos.y && frame.pos.y < top;
  }
  void scaleAroundPoint(Shape& shape, const point_t& origin, double k)
  {
    if (!std::isfinite(origin.x) || !std::isfinite(origin.y) || !std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Invalid scale parametrs");
    }
    if (k == 1)
    {
      return;
    }
    const point_t pos1 = shape.getFrameRect().pos;
    shape.move(pos1);
    const point_t pos2 = shape.getFrameRect().pos;
    const point_t center = {pos1.x - (pos2.x - pos1.x), pos1.y - (pos2.y - pos1.y)};
    shape.move(center);
    const double dx = (center.x - origin.x) * (k - 1);
    const double dy = (center.y - origin.y) * (k - 1);
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Scale offset overflow");
    }
    shape.scale(k);
    shape.move(dx, dy);
  }

  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& origin, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleAroundPoint(*shapes[i], origin, k);
    }
  }

  rectangle_t getOverallFrame(const Shape* const* shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    const point_t ref = first.pos;
    double min_dx = -first.width / 2;
    double max_dx = first.width / 2;
    double min_dy = -first.height / 2;
    double max_dy = first.height / 2;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double rel_x = frame.pos.x - ref.x;
      const double rel_y = frame.pos.y - ref.y;
      if (!std::isfinite(rel_x) || !std::isfinite(rel_y))
      {
        throw std::overflow_error("Overall frame overflow");
      }
      const double left = rel_x - frame.width / 2;
      const double right = rel_x + frame.width / 2;
      const double bottom = rel_y - frame.height / 2;
      const double top = rel_y + frame.height / 2;
      if (left < min_dx)
      {
        min_dx = left;
      }
      if (right > max_dx)
      {
        max_dx = right;
      }
      if (bottom < min_dy)
      {
        min_dy = bottom;
      }
      if (top > max_dy)
      {
        max_dy = top;
      }
    }
    const double width = max_dx - min_dx;
    const double height = max_dy - min_dy;
    const double pos_x = ref.x + min_dx + width / 2;
    const double pos_y = ref.y + min_dy + height / 2;
    const rectangle_t overall = {width, height, {pos_x, pos_y}};
    if (!std::isfinite(min_dx) || !std::isfinite(max_dx) || !std::isfinite(min_dy) || !std::isfinite(max_dy)
        || !isFrameRepresentable(overall))
    {
      throw std::overflow_error("Overall frame overflow");
    }
    return overall;
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << frame.width << " " << frame.height << " " << frame.pos.x << " " << frame.pos.y << "\n";
  }

  void printShapesInfo(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      if (!std::isfinite(area) || !isFrameRepresentable(frame))
      {
        throw std::overflow_error("Shape parameters overflow");
      }
      total_area += area;
    }
    if (!std::isfinite(total_area))
    {
      throw std::invalid_argument("Total area overflow");
    }
    const rectangle_t overall = getOverallFrame(shapes, count);
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << shapes[i]->getArea() << " ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << total_area << "\n";
    printFrame(overall);
  }
}

int main()
{
  kilyan::Rectangle rect(4, 2, {1, 1});
  kilyan::Xquare xq(3, {0, 2});
  const std::size_t count = 2;
  kilyan::Shape* const shapes[count] = {&rect, &xq};
  kilyan::printShapesInfo(shapes, count);
  double x = 0.0;
  double y = 0.0;
  double k = 0.0;
  if (!(std::cin >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k) || k <= 0.0)
  {
    std::cerr << "Invalid input\n";
    return 1;
  }
  if (!std::cin.eof())
  {
    const int next = std::cin.peek();
    if (next != EOF && !std::isspace(static_cast< unsigned char >(next)))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }
  }
  try
  {
    kilyan::scaleShapes(shapes, count, {x, y}, k);
    kilyan::printShapesInfo(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
