#include "shape-utils.hpp"
#include "../common/shape-utils.hpp"

#include <algorithm>
#include <cmath>
#include <ostream>
#include <stdexcept>

namespace bulgakov
{
  namespace
  {
    constexpr double kTwo = 2.0;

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

    return rectangle_t{right - left, top - bottom, point_t{(left + right) / kTwo, (bottom + top) / kTwo}};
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
    out << '(' << frame.width << ", " << frame.height << ", " << frame.pos.x << ", " << frame.pos.y << ')';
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
