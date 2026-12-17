#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"
namespace kilyan
{
  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& origin, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleAroundPoint(*shapes[i], origin, k);
    }
  }

  rectangle_t getOverallFrame(const Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("Empty shapes array");
    }
    frame_bounds_t bounds = initFrameBounds(shapes[0]->getFrameRect());
    for (std::size_t i = 1; i < count; ++i)
    {
      includeFrameBounds(bounds, shapes[i]->getFrameRect());
    }
    return finalizeFrameBounds(bounds);
  }

  void printShapesInfo(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      accumulateShapeArea(*shapes[i], total_area);
    }
    const rectangle_t overall = getOverallFrame(shapes, count);
    for (std::size_t i = 0; i < count; ++i)
    {
      printShapeLine(*shapes[i]);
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
  kilyan::point_t origin = {0.0, 0.0};
  double k = 0.0;
  if (!kilyan::readScaleParams(origin, k))
  {
    std::cerr << "Invalid input\n";
    return 1;
  }
  try
  {
    kilyan::scaleShapes(shapes, count, origin, k);
    kilyan::printShapesInfo(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
