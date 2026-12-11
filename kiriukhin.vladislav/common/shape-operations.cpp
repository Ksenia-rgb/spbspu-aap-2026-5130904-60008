#include <shape-operations.hpp>

#include <algorithm>
#include <stdexcept>

namespace kiriukhin {
  rectangle_t mergeFrames(const rectangle_t first, const rectangle_t second)
  {
    const double half = 0.5;
    const double left = std::min(first.pos.x - first.width * half, second.pos.x - second.width * half);
    const double right = std::max(first.pos.x + first.width * half, second.pos.x + second.width * half);
    const double bottom = std::min(first.pos.y - first.height * half, second.pos.y - second.height * half);
    const double top = std::max(first.pos.y + first.height * half, second.pos.y + second.height * half);
    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {left + width * half, bottom + height * half}};
  }

  void scaleAbout(Shape & shape, const point_t center, const double factor)
  {
    if (factor <= 0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t before = shape.getFrameRect().pos;
    shape.move(center);
    const point_t after = shape.getFrameRect().pos;
    shape.scale(factor);
    shape.move(factor * (before.x - after.x), factor * (before.y - after.y));
  }
}
