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
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace hedeya
{
  constexpr hedeya::point_t RECTANGLE_CENTER{0.0, 0.0};
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 2.0;
  constexpr hedeya::point_t CIRCLE_CENTER{4.0, 4.0};
  constexpr double CIRCLE_RADIUS = 1.5;
  constexpr hedeya::point_t TRIANGLE_FIRST{-6.0, -2.0};
  constexpr hedeya::point_t TRIANGLE_SECOND{-2.0, -2.0};
  constexpr hedeya::point_t TRIANGLE_THIRD{-4.0, 2.0};
  constexpr hedeya::point_t INNER_RECTANGLE_CENTER{8.0, 0.0};
  constexpr double INNER_RECTANGLE_WIDTH = 2.0;
  constexpr double INNER_RECTANGLE_HEIGHT = 2.0;
  constexpr hedeya::point_t INNER_CIRCLE_CENTER{8.0, 4.0};
  constexpr double INNER_CIRCLE_RADIUS = 1.0;
  constexpr int OUTPUT_PRECISION = 2;

  void printComposite(const hedeya::CompositeShape& composite, const char* title)
  {
    std::cout << title << "\n";
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << i + 1 << ". ";
      hedeya::printShape(std::cout, composite.at(i));
      std::cout << "\n";
    }
    std::cout << "Total area: " << composite.getArea() << "\n";
    std::cout << "Overall frame: ";
    hedeya::printFrameRect(std::cout, composite.getFrameRect());
    std::cout << "\n";
  }
}

int main()
{
  using namespace hedeya;

  hedeya::CompositeShape shapes;
  shapes.append(hedeya::Rectangle(RECTANGLE_CENTER, RECTANGLE_WIDTH, RECTANGLE_HEIGHT));
  shapes.append(hedeya::Circle(CIRCLE_CENTER, CIRCLE_RADIUS));
  shapes.add(1, hedeya::Triangle(TRIANGLE_FIRST, TRIANGLE_SECOND, TRIANGLE_THIRD));

  hedeya::CompositeShape inner;
  inner.append(hedeya::Rectangle(INNER_RECTANGLE_CENTER, INNER_RECTANGLE_WIDTH, INNER_RECTANGLE_HEIGHT));
  inner.append(hedeya::Circle(INNER_CIRCLE_CENTER, INNER_CIRCLE_RADIUS));
  shapes.append(inner);

  std::cout << std::fixed << std::setprecision(OUTPUT_PRECISION);
  printComposite(shapes, "Composite shape before scaling:");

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

  hedeya::scaleShape(shapes, hedeya::point_t{x, y}, factor);
  printComposite(shapes, "Composite shape after scaling:");

  return EXIT_SUCCESS;
}

#endif
