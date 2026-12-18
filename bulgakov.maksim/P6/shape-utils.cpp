#include "shape-utils.hpp"

#include <algorithm>
#include <cmath>
#include <ostream>
#include <stdexcept>

namespace bulgakov
{
  namespace
  {
    constexpr double kTwo = 2.0;

    void requirePositive(double value, const char *message)
    {
      if (!std::isfinite(value) || value <= 0.0)
      {
        throw std::invalid_argument(message);
      }
    }

    void requirePoint(point_t point)
    {
      if (!std::isfinite(point.x) || !std::isfinite(point.y))
      {
        throw std::invalid_argument("Coordinates must be finite");
      }
    }

    double calculateTotalArea(const CompositeShape &shapes, std::size_t index)
    {
      if (index == shapes.size())
      {
        return 0.0;
      }
      return shapes.get(index).getArea() + calculateTotalArea(shapes, index + 1);
    }
  }

  rectangle_t getTotalFrame(const CompositeShape &shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("Cannot calculate a frame rectangle for an empty collection");
    }

    const rectangle_t first = shapes.first().getFrameRect();
    double left = first.pos.x - first.width / kTwo;
    double right = first.pos.x + first.width / kTwo;
    double bottom = first.pos.y - first.height / kTwo;
    double top = first.pos.y + first.height / kTwo;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.get(i).getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / kTwo);
      right = std::max(right, frame.pos.x + frame.width / kTwo);
      bottom = std::min(bottom, frame.pos.y - frame.height / kTwo);
      top = std::max(top, frame.pos.y + frame.height / kTwo);
    }

    return rectangle_t{
      right - left,
      top - bottom,
      point_t{(left + right) / kTwo, (bottom + top) / kTwo}
    };
  }

  void scaleAbout(Shape &shape, point_t pivot, double coefficient)
  {
    requirePoint(pivot);
    requirePositive(coefficient, "Scale coefficient must be positive and finite");

    const point_t before = shape.getFrameRect().pos;
    const point_t target{
      pivot.x + coefficient * (before.x - pivot.x),
      pivot.y + coefficient * (before.y - pivot.y)
    };
    requirePoint(target);

    shape.scale(coefficient);
    const point_t after = shape.getFrameRect().pos;
    shape.move(target.x - after.x, target.y - after.y);
  }

  void scaleAll(CompositeShape &shapes, point_t pivot, double coefficient)
  {
    requirePoint(pivot);
    requirePositive(coefficient, "Scale coefficient must be positive and finite");
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleAbout(shapes.get(i), pivot, coefficient);
    }
  }

  void printFrame(std::ostream &out, rectangle_t frame)
  {
    out << '(' << frame.width << ", " << frame.height << ", "
        << frame.pos.x << ", " << frame.pos.y << ')';
  }

  void printShapes(std::ostream &out, const CompositeShape &shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.get(i);
      const double area = shape.getArea();
      out << i + 1 << ": area=" << area << " frame=";
      printFrame(out, shape.getFrameRect());
      out << '\n';
    }

    const double total_area = calculateTotalArea(shapes, 0);
    out << "TOTAL area=" << total_area << " frame=";
    printFrame(out, getTotalFrame(shapes));
    out << '\n';
  }
}
