#include "shape-utils.hpp"
#include <algorithm>
#include <iostream>
#include "base-types.hpp"
#include "shape.hpp"

namespace tirkacheva
{
  constexpr double two = 2.0;

  void scaleFromPoint(Shape& shape, point_t point, double k)
  {
    const point_t center = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move({point.x + k * (center.x - point.x), point.y + k * (center.y - point.y)});
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << ".\n";
  }

  rectangle_t unionFrame(const rectangle_t& first, const rectangle_t& second)
  {
    const double min_x = std::min(first.pos.x - first.width / two, second.pos.x - second.width / two);
    const double max_x = std::max(first.pos.x + first.width / two, second.pos.x + second.width / two);
    const double min_y = std::min(first.pos.y - first.height / two, second.pos.y - second.height / two);
    const double max_y = std::max(first.pos.y + first.height / two, second.pos.y + second.height / two);
    return rectangle_t{max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
  }
}
