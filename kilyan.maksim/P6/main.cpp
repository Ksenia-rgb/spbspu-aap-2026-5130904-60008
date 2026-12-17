#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"
#include "composite-shape.hpp"
namespace kilyan
{
  void scaleComposite(CompositeShape& shapes, const point_t& origin, double k)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleAroundPoint(shapes.get(i), origin, k);
    }
  }

  rectangle_t getCompositeFrame(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("CompositeShape is empty");
    }
    frame_bounds_t bounds = initFrameBounds(shapes.first().getFrameRect());
    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      includeFrameBounds(bounds, shapes.get(i).getFrameRect());
    }
    return finalizeFrameBounds(bounds);
  }

  void printCompositeInfo(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("CompositeShape is empty");
    }
    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      accumulateShapeArea(shapes.at(i), total_area);
    }
    const rectangle_t overall = getCompositeFrame(shapes);
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      printShapeLine(shapes.get(i));
    }
    std::cout << total_area << "\n";
    printFrame(overall);
  }
}

int main()
{
  kilyan::CompositeShape shapes;
  shapes.append(kilyan::Rectangle(4, 2, {1, 1}));
  shapes.preappend(kilyan::Xquare(3, {0, 2}));
  shapes.add(kilyan::Rectangle(2, 4, {3, 1}), 1);
  kilyan::printCompositeInfo(shapes);
  kilyan::point_t origin = {0.0, 0.0};
  double k = 0.0;
  if (!kilyan::readScaleParams(origin, k))
  {
    std::cerr << "Invalid input\n";
    return 1;
  }
  try
  {
    kilyan::CompositeShape scaled(shapes);
    kilyan::scaleComposite(scaled, origin, k);
    kilyan::printCompositeInfo(scaled);
    shapes.swap(scaled);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
