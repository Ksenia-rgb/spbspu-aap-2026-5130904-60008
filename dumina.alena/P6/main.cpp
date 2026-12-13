#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"
#include "polymorphic-shape.hpp"

namespace dumina
{
  const std::string ERROR_INPUT = "Error: expected exactly three numbers: x y factor";
  const std::string ERROR_FACTOR = "Error: scale factor must be finite and positive";
  const std::string ALLOWED_NUMBER_CHARS = "+-0123456789.eE";
  const int EXIT_OK = 0;
  const int EXIT_ERROR = 1;
  const std::size_t BAD_INDEX = 100;
  const double HALF = 0.5;
  constexpr double BUBBLE_X = -4.0;
  constexpr double BUBBLE_Y = 3.0;
  constexpr double BUBBLE_RADIUS = 2.0;
  constexpr double BUBBLE_CIRCLE_X = -3.5;
  constexpr double BUBBLE_CIRCLE_Y = 3.5;
  constexpr double ORIGIN = 0.0;
  constexpr double ONE = 1.0;
  constexpr double TWO = 2.0;
  constexpr double THREE = 3.0;
  constexpr double FIVE = 5.0;
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double CIRCLE_RADIUS = 1.5;
  constexpr double TWENTY = 20.0;
  constexpr double SEVEN = 7.0;
  constexpr double UNIT_RADIUS = 1.0;

  bool isPositiveFinite(double value)
  {
    return std::isfinite(value) && value > 0.0;
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }

  void printShapes(const std::string& title, const CompositeShape& shapes)
  {
    std::cout << "=== " << title << " ===\n";
    if (shapes.empty())
    {
      std::cout << "Composite shape is empty\n";
      return;
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      std::cout << "Shape " << i + 1 << ": area = " << shapes.at(i).getArea() << "; frame: ";
      printFrame(shapes.at(i).getFrameRect());
    }
    std::cout << "Total area = " << shapes.getArea() << '\n';
    std::cout << "Total frame: ";
    printFrame(shapes.getFrameRect());
  }

  void scaleAll(CompositeShape& shapes, const point_t& center, double factor)
  {
    shapes.scaleAbout(center, factor);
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
  void demonstrateExtendedInterface(const CompositeShape& shapes)
  {
    std::cout << "=== Extended interface ===\n";
    const CompositeShape bigger = shapes.append(shapes);
    std::cout << "const append(const CompositeShape&): original size = " << shapes.size()
              << ", new size = " << bigger.size() << '\n';
    CompositeShape target = shapes;
    target.append(shapes);
    std::cout << "append(const CompositeShape&): size = " << target.size() << '\n';
    target.preappend(CompositeShape(shapes));
    std::cout << "preappend(CompositeShape&&): size = " << target.size() << '\n';
    CompositeShape donor = shapes;
    target.add(1, std::move(donor));
    std::cout << "add(1, CompositeShape&&): size = " << target.size() << ", donor size = " << donor.size() << '\n';

    CompositeShape merged = shapes;
    std::cout << "merge(own first shape): duplicates = " << merged.merge(merged.first()) << ", size = " << merged.size()
              << '\n';
    std::cout << "merge(Circle): duplicates = "
              << merged.merge(Circle({dumina::TWENTY, dumina::TWENTY}, dumina::UNIT_RADIUS))
              << ", size = " << merged.size() << '\n';
    std::cout << "merge(itself): duplicates = " << merged.merge(merged) << ", size = " << merged.size() << '\n';
    std::cout << "premerge(shapes): duplicates = " << merged.premerge(shapes) << ", size = " << merged.size() << '\n';
    std::cout << "mergeAt(1, own last shape): duplicates = " << merged.mergeAt(1, merged.last())
              << ", size = " << merged.size() << '\n';
    std::cout << "merge(): removed = " << merged.merge()
              << ", const premerge(): " << static_cast< const CompositeShape& >(merged).premerge()
              << ", const mergeAt(): " << static_cast< const CompositeShape& >(merged).mergeAt() << '\n';

    PolymorphicCompositeShape group(shapes);
    const PolymorphicCompositeShape group_copy(
        shapes.append(Circle({dumina::SEVEN, dumina::SEVEN}, dumina::UNIT_RADIUS)));
    Shape* const as_shape = &group;
    std::cout << "polymorphic group: area = " << as_shape->getArea() << ", frame: ";
    printFrame(as_shape->getFrameRect());
    std::cout << "polymorphic group built from const append: size = " << group_copy.size() << '\n';
  }
}

int main()
{
  using dumina::Bubble;
  using dumina::Circle;
  using dumina::CompositeShape;
  using dumina::point_t;
  using dumina::PolymorphicCompositeShape;
  using dumina::Rectangle;

  try
  {
    PolymorphicCompositeShape inner;
    inner.append(Rectangle({dumina::ONE, dumina::ONE}, dumina::TWO, dumina::TWO));
    inner.append(Circle({dumina::THREE, dumina::ONE}, dumina::ONE));

    PolymorphicCompositeShape group;
    group.append(Bubble({dumina::BUBBLE_X, dumina::BUBBLE_Y}, dumina::BUBBLE_RADIUS,
        {dumina::BUBBLE_CIRCLE_X, dumina::BUBBLE_CIRCLE_Y}));
    group.append(inner.asShape());

    CompositeShape shapes;
    shapes.preappend(Rectangle({dumina::ORIGIN, dumina::ORIGIN}, dumina::RECTANGLE_WIDTH, dumina::TWO));
    shapes.append(Circle({dumina::FIVE, dumina::FIVE}, dumina::CIRCLE_RADIUS));
    shapes.add(1, group.asShape());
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
