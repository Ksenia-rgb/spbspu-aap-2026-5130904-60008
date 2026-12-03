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
    rectangle_t frame = shapes[0]->getFrameRect();
    double min_x = frame.pos.x - frame.width / 2;
    double max_x = frame.pos.x + frame.width / 2;
    double min_y = frame.pos.y - frame.height / 2;
    double max_y = frame.pos.y + frame.height / 2;
    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();
      if (min_x >= (frame.pos.x - frame.width / 2))
      {
        min_x = (frame.pos.x - frame.width / 2);
      }
      if (max_x <= (frame.pos.x + frame.width / 2))
      {
        max_x = (frame.pos.x + frame.width / 2);
      }
      if (min_y >= (frame.pos.y - frame.height / 2))
      {
        min_y = (frame.pos.y - frame.height / 2);
      }
      if (max_y <= (frame.pos.y + frame.height / 2))
      {
        max_y = (frame.pos.y + frame.height / 2);
      }
    }
    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const double pos_x = min_x + width / 2;
    const double pos_y = min_y + height / 2;
    if (!std::isfinite(max_x) || !std::isfinite(height) || !std::isfinite(max_y) || !std::isfinite(min_y))
    {
      throw std::overflow_error("Overall frame overflow");
    }
    if (!std::isfinite(width) || !std::isfinite(min_x) || !std::isfinite(pos_x) || !std::isfinite(pos_y))
    {
      throw std::invalid_argument("Overall frame overflow");
    }
    return {width, height, {pos_x, pos_y}};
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
      if (!std::isfinite(area) || !std::isfinite(frame.width) || !std::isfinite(frame.height)
          || !std::isfinite(frame.pos.x) || !std::isfinite(frame.pos.y))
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
