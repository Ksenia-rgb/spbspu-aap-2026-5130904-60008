#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>

#include "shape-utils.hpp"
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
      throw std::invalid_argument("Invalid scale parameters");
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

  frame_bounds_t initFrameBounds(const rectangle_t& first)
  {
    return {first.pos, -first.width / 2, first.width / 2, -first.height / 2, first.height / 2};
  }

  void includeFrameBounds(frame_bounds_t& bounds, const rectangle_t& frame)
  {
    const double rel_x = frame.pos.x - bounds.ref.x;
    const double rel_y = frame.pos.y - bounds.ref.y;
    if (!std::isfinite(rel_x) || !std::isfinite(rel_y))
    {
      throw std::overflow_error("Overall frame overflow");
    }
    const double left = rel_x - frame.width / 2;
    const double right = rel_x + frame.width / 2;
    const double bottom = rel_y - frame.height / 2;
    const double top = rel_y + frame.height / 2;
    if (left < bounds.min_dx)
    {
      bounds.min_dx = left;
    }
    if (right > bounds.max_dx)
    {
      bounds.max_dx = right;
    }
    if (bottom < bounds.min_dy)
    {
      bounds.min_dy = bottom;
    }
    if (top > bounds.max_dy)
    {
      bounds.max_dy = top;
    }
  }

  rectangle_t finalizeFrameBounds(const frame_bounds_t& bounds)
  {
    const double width = bounds.max_dx - bounds.min_dx;
    const double height = bounds.max_dy - bounds.min_dy;
    const double pos_x = bounds.ref.x + bounds.min_dx + width / 2;
    const double pos_y = bounds.ref.y + bounds.min_dy + height / 2;
    const rectangle_t overall = {width, height, {pos_x, pos_y}};
    if (!std::isfinite(bounds.min_dx) || !std::isfinite(bounds.max_dx) || !std::isfinite(bounds.min_dy)
        || !std::isfinite(bounds.max_dy) || !isFrameRepresentable(overall))
    {
      throw std::overflow_error("Overall frame overflow");
    }
    return overall;
  }

  void accumulateShapeArea(const Shape& shape, double& total_area)
  {
    const double area = shape.getArea();
    const rectangle_t frame = shape.getFrameRect();
    if (!std::isfinite(area) || !isFrameRepresentable(frame))
    {
      throw std::overflow_error("Shape parameters overflow");
    }
    total_area += area;
    if (!std::isfinite(total_area))
    {
      throw std::overflow_error("Total area overflow");
    }
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << frame.width << " " << frame.height << " " << frame.pos.x << " " << frame.pos.y << "\n";
  }

  void printShapeLine(const Shape& shape)
  {
    std::cout << shape.getArea() << " ";
    printFrame(shape.getFrameRect());
  }

  bool readScaleParams(point_t& origin, double& k)
  {
    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    if (!(std::cin >> x >> y >> factor) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(factor)
        || factor <= 0.0)
    {
      return false;
    }
    if (!std::cin.eof())
    {
      const int next = std::cin.peek();
      if (next != EOF && !std::isspace(static_cast< unsigned char >(next)))
      {
        return false;
      }
    }
    origin = {x, y};
    k = factor;
    return true;
  }
}
