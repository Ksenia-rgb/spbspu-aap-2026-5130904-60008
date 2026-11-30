#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

#include "bubble.hpp"
#include "circle.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

using dumina::Bubble;
using dumina::Circle;
using dumina::point_t;
using dumina::Rectangle;
using dumina::rectangle_t;
using dumina::Shape;

namespace
{
  const std::string ERROR_INPUT = "Error: expected three numbers: x y factor";
  const std::string ERROR_FACTOR = "Error: scale factor must be positive";
  const int EXIT_OK = 0;
  const int EXIT_ERROR = 1;
  const std::size_t SHAPES_COUNT = 3;
  const double HALF = 0.5;

  const double RECTANGLE_WIDTH = 4.0;
  const double RECTANGLE_HEIGHT = 2.0;

  const double CIRCLE_X = 5.0;
  const double CIRCLE_Y = 5.0;
  const double CIRCLE_RADIUS = 1.5;

  const double BUBBLE_X = -4.0;
  const double BUBBLE_Y = 3.0;
  const double BUBBLE_RADIUS = 2.0;
  const double BUBBLE_POINT_X = -3.5;
  const double BUBBLE_POINT_Y = 3.5;

  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }

  rectangle_t getTotalFrame(Shape* const* shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * HALF;
    double right = first.pos.x + first.width * HALF;
    double bottom = first.pos.y - first.height * HALF;
    double top = first.pos.y + first.height * HALF;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * HALF);
      right = std::max(right, frame.pos.x + frame.width * HALF);
      bottom = std::min(bottom, frame.pos.y - frame.height * HALF);
      top = std::max(top, frame.pos.y + frame.height * HALF);
    }
    return {right - left, top - bottom, {(left + right) * HALF, (bottom + top) * HALF}};
  }

  void printShapes(const std::string& title, Shape* const* shapes, std::size_t count)
  {
    std::cout << "=== " << title << " ===\n";
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      std::cout << "Shape " << i + 1 << ": area = " << area << "; frame: ";
      printFrame(shapes[i]->getFrameRect());
      total_area += area;
    }
    std::cout << "Total area = " << total_area << '\n';
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes, count));
  }

  void scaleAboutPoint(Shape& shape, const point_t& center, double factor)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(center);
    const point_t after = shape.getFrameRect().pos;
    const double dx = after.x - before.x;
    const double dy = after.y - before.y;
    shape.scale(factor);
    shape.move(-dx * factor, -dy * factor);
  }

  void scaleAll(Shape* const* shapes, std::size_t count, const point_t& center, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleAboutPoint(*shapes[i], center, factor);
    }
  }

  bool readParameters(point_t& center, double& factor)
  {
    std::cout << "Enter scaling center x y and factor: ";
    return static_cast< bool >(std::cin >> center.x >> center.y >> factor);
  }
}

int main()
{
  try
  {
    Rectangle rectangle({0.0, 0.0}, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
    Circle circle({CIRCLE_X, CIRCLE_Y}, CIRCLE_RADIUS);
    Bubble bubble({BUBBLE_X, BUBBLE_Y}, BUBBLE_RADIUS, {BUBBLE_POINT_X, BUBBLE_POINT_Y});
    Shape* shapes[SHAPES_COUNT] = {&rectangle, &circle, &bubble};

    point_t center = {0.0, 0.0};
    double factor = 0.0;
    if (!readParameters(center, factor))
    {
      std::cerr << ERROR_INPUT << '\n';
      return EXIT_ERROR;
    }
    if (factor <= 0.0)
    {
      std::cerr << ERROR_FACTOR << '\n';
      return EXIT_ERROR;
    }

    printShapes("Before scaling", shapes, SHAPES_COUNT);
    scaleAll(shapes, SHAPES_COUNT, center, factor);
    printShapes("After scaling", shapes, SHAPES_COUNT);
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return EXIT_ERROR;
  }
  return EXIT_OK;
}
