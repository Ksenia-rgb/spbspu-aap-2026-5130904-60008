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
    const point_t pos1 = shape.getFrameRect().pos;
    shape.move(origin);
    const point_t pos2 = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move((pos1.x - pos2.x) * k, (pos1.y - pos2.y) * k);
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
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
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
      std::cout << shapes[i]->getArea() << " ";
      printFrame(shapes[i]->getFrameRect());
      total_area += shapes[i]->getArea();
    }
    std::cout << total_area << "\n";
    printFrame(getOverallFrame(shapes, count));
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
  if (!(std::cin >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k) || k <= 0.0
      || !((std::cin >> std::ws).eof()))
  {
    std::cerr << "Invalid input\n";
    return 1;
  }
  kilyan::scaleShapes(shapes, count, {x, y}, k);
  kilyan::printShapesInfo(shapes, count);
  return 0;
}
