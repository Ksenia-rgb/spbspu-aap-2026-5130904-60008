#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"

namespace dumina
{
  const std::string ERROR_INPUT = "Error: expected exactly three numbers: x y factor";
  const std::string ERROR_FACTOR = "Error: scale factor must be finite and positive";
  const std::string ALLOWED_NUMBER_CHARS = "+-0123456789.eE";
  const int EXIT_OK = 0;
  const int EXIT_ERROR = 1;
  const std::size_t BAD_INDEX = 100;
  const double HALF = 0.5;

  bool isPositiveFinite(double value)
  {
    return std::isfinite(value) && value > 0.0;
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }

  rectangle_t unionFrames(const rectangle_t& first, const rectangle_t& second)
  {
    const double left = std::min(first.pos.x - first.width * HALF, second.pos.x - second.width * HALF);
    const double right = std::max(first.pos.x + first.width * HALF, second.pos.x + second.width * HALF);
    const double bottom = std::min(first.pos.y - first.height * HALF, second.pos.y - second.height * HALF);
    const double top = std::max(first.pos.y + first.height * HALF, second.pos.y + second.height * HALF);
    return {right - left, top - bottom, {(left + right) * HALF, (bottom + top) * HALF}};
  }

  void printShapes(const std::string& title, const CompositeShape& shapes)
  {
    std::cout << "=== " << title << " ===\n";
    if (shapes.empty())
    {
      std::cout << "Composite shape is empty\n";
      return;
    }
    double totalArea = 0.0;
    rectangle_t totalFrame = shapes.first().getFrameRect();
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.at(i).getArea();
      std::cout << "Shape " << i + 1 << ": area = " << area << "; frame: ";
      printFrame(shapes.at(i).getFrameRect());
      totalArea += area;
      totalFrame = unionFrames(totalFrame, shapes.at(i).getFrameRect());
    }
    std::cout << "Total area = " << totalArea << '\n';
    std::cout << "Total frame: ";
    printFrame(totalFrame);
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

  void scaleAll(CompositeShape& shapes, const point_t& center, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleAboutPoint(shapes.get(i), center, factor);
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
    std::string xText;
    std::string yText;
    std::string factorText;
    std::string extra;
    if (!(stream >> xText >> yText >> factorText) || (stream >> extra))
    {
      return false;
    }
    return parseNumber(xText, center.x) && parseNumber(yText, center.y) && parseNumber(factorText, factor);
  }

  void demonstrateInterface(const CompositeShape& shapes)
  {
    std::cout << "=== Composite interface ===\n";
    std::cout << "size = " << shapes.size() << ", empty = " << shapes.empty() << '\n';
    std::cout << "first area = " << shapes.first().getArea() << ", last area = " << shapes.last().getArea() << '\n';

    CompositeShape copy = shapes;
    copy.dropFirst();
    std::cout << "copy after dropFirst: size = " << copy.size() << " (original size = " << shapes.size() << ")\n";

    CompositeShape moved = std::move(copy);
    moved.remove(0);
    std::cout << "moved after remove(0): size = " << moved.size() << " (moved-from size = " << copy.size() << ")\n";

    moved.dropLast();
    std::cout << "moved after dropLast: empty = " << moved.empty() << '\n';

    try
    {
      shapes.at(BAD_INDEX);
    }
    catch (const std::out_of_range& error)
    {
      std::cout << "at(" << BAD_INDEX << ") threw: " << error.what() << '\n';
    }
  }
}

int main()
{
  using dumina::Bubble;
  using dumina::Circle;
  using dumina::CompositeShape;
  using dumina::point_t;
  using dumina::Rectangle;

  try
  {
    CompositeShape shapes;
    shapes.preappend(Bubble({-4.0, 3.0}, 2.0, {-3.5, 3.5}));
    shapes.append(Rectangle({0.0, 0.0}, 4.0, 2.0));
    shapes.add(1, Circle({5.0, 5.0}, 1.5));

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

    dumina::printShapes("Before scaling", shapes);
    dumina::scaleAll(shapes, center, factor);
    dumina::printShapes("After scaling", shapes);
    dumina::demonstrateInterface(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return dumina::EXIT_ERROR;
  }
  return dumina::EXIT_OK;
}
