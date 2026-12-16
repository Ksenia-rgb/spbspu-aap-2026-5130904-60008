#include <algorithm>
#include <cstddef>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace dumina
{
  const std::string ERROR_INPUT = "Error: expected three numbers: x y factor";
  const std::string ERROR_FACTOR = "Error: scale factor must be positive";
  const std::string ALLOWED_NUMBER_CHARS = "+-0123456789.eE";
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

  bool isPositiveFinite(double value)
  {
    return std::isfinite(value) && value > 0.0;
  }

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
  bool parseNumber(const std::string& text, double& value)
  {
    if (text.empty() || text.find_first_not_of(ALLOWED_NUMBER_CHARS) != std::string::npos)
    {
      return false;
    }
    char* end = nullptr;
    value = std::strtod(text.c_str(), &end);
    const bool wholeTextUsed = (end == text.c_str() + text.size());
    return wholeTextUsed && std::isfinite(value);
  }

  bool readParameters(point_t& center, double& factor)
  {
    std::cout << "Enter scaling center x y and factor: ";
    std::string line;
    if (!std::getline(std::cin, line))
    {
      return false;
    }
    std::istringstream stream(line);
    std::string x_text;
    std::string y_text;
    std::string factor_text;
    std::string extra;
    if (!(stream >> x_text >> y_text >> factor_text) || (stream >> extra))
    {
      return false;
    }
    return parseNumber(x_text, center.x) && parseNumber(y_text, center.y) && parseNumber(factor_text, factor);
  }
}

int main()
{
  using dumina::Bubble;
  using dumina::Circle;
  using dumina::point_t;
  using dumina::Rectangle;
  using dumina::rectangle_t;
  using dumina::Shape;

  try
  {
    Rectangle rectangle({0.0, 0.0}, dumina::RECTANGLE_WIDTH, dumina::RECTANGLE_HEIGHT);
    Circle circle({dumina::CIRCLE_X, dumina::CIRCLE_Y}, dumina::CIRCLE_RADIUS);
    Bubble bubble(
        {dumina::BUBBLE_X, dumina::BUBBLE_Y}, dumina::BUBBLE_RADIUS, {dumina::BUBBLE_POINT_X, dumina::BUBBLE_POINT_Y});
    Shape* shapes[dumina::SHAPES_COUNT] = {&rectangle, &circle, &bubble};

    point_t center = {0.0, 0.0};
    double factor = 0.0;
    if (!dumina::readParameters(center, factor))
    {
      std::cerr << dumina::ERROR_INPUT << '\n';
      return dumina::EXIT_ERROR;
    }
    if (!dumina::isPositiveFinite(factor))
    {
      std::cerr << dumina::ERROR_FACTOR << '\n';
      return dumina::EXIT_ERROR;
    }

    printShapes("Before scaling", shapes, dumina::SHAPES_COUNT);
    scaleAll(shapes, dumina::SHAPES_COUNT, center, factor);
    printShapes("After scaling", shapes, dumina::SHAPES_COUNT);
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return dumina::EXIT_ERROR;
  }
  return dumina::EXIT_OK;
}
