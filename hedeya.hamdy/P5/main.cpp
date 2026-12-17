#ifndef MAIN_CPP
#define MAIN_CPP

#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/read-scaling.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-output.hpp"
#include "../common/shape-transform.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"

namespace hedeya
{
  constexpr hedeya::point_t RECTANGLE_CENTER{0.0, 0.0};
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 3.0;
  constexpr hedeya::point_t CIRCLE_CENTER{6.0, 2.0};
  constexpr double CIRCLE_RADIUS = 2.0;
  constexpr hedeya::point_t TRIANGLE_FIRST{-5.0, -2.0};
  constexpr hedeya::point_t TRIANGLE_SECOND{-1.0, -2.0};
  constexpr hedeya::point_t TRIANGLE_THIRD{-3.0, 2.0};
  constexpr int OUTPUT_PRECISION = 2;
}

int main()
{
  using namespace hedeya;

  hedeya::Rectangle rectangle(RECTANGLE_CENTER, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
  hedeya::Circle circle(CIRCLE_CENTER, CIRCLE_RADIUS);
  hedeya::Triangle triangle(TRIANGLE_FIRST, TRIANGLE_SECOND, TRIANGLE_THIRD);

  hedeya::Shape* shapes[] = {&rectangle, &circle, &triangle};
  constexpr std::size_t SHAPES_COUNT = sizeof(shapes) / sizeof(shapes[0]);

  std::cout << std::fixed << std::setprecision(OUTPUT_PRECISION);

  std::cout << "Shapes before scaling:\n";
  hedeya::printShapes(std::cout, shapes, SHAPES_COUNT);
  std::cout << "Total area: " << hedeya::getTotalArea(shapes, SHAPES_COUNT) << "\n";
  std::cout << "Overall frame: ";
  hedeya::printFrameRect(std::cout, hedeya::getOverallFrameRect(shapes, SHAPES_COUNT));
  std::cout << "\n";

  double x = 0.0;
  double y = 0.0;
  double factor = 0.0;
  if (!readScalingParameters(x, y, factor))
  {
    std::cerr << "Invalid scaling parameters\n";
    return EXIT_FAILURE;
  }
  if (factor <= 0.0)
  {
    std::cerr << "Scaling factor must be positive\n";
    return EXIT_FAILURE;
  }

  scaleShapes(shapes, SHAPES_COUNT, hedeya::point_t{x, y}, factor);

  std::cout << "Shapes after scaling:\n";
  hedeya::printShapes(std::cout, shapes, SHAPES_COUNT);
  std::cout << "Total area: " << hedeya::getTotalArea(shapes, SHAPES_COUNT) << "\n";
  std::cout << "Overall frame: ";
  hedeya::printFrameRect(std::cout, hedeya::getOverallFrameRect(shapes, SHAPES_COUNT));
  std::cout << "\n";

  return EXIT_SUCCESS;
}

#endif
