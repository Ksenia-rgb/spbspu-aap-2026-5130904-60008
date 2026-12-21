#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"

namespace teplikov
{
  bool readNumber(std::istream&, double&);
  void scaleShapes(Shape* const*, std::size_t, const point_t&, double);
  void printShapes(const Shape* const*, std::size_t);
  void printFrameRect(const rectangle_t&);
}

int main()
{
  try
  {
    std::cout.exceptions(std::ios::badbit | std::ios::failbit);
    const double two = 2.0;
    const double three = 3.0;
    const double four = 4.0;
    const double five = 5.0;
    teplikov::Rectangle rectangle({four, two, {1.0, two}});
    teplikov::Circle circle({-two, 1.0}, two);
    teplikov::Bubble bubble({four, -1.0}, three, {five, -1.0});
    teplikov::Shape* const shapes[] = {&rectangle, &circle, &bubble};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling\n";
    teplikov::printShapes(shapes, count);
    std::cout << "Enter pivot x, pivot y, and a positive scale factor:\n";

    teplikov::point_t pivot{};
    double factor = 0.0;
    if (!teplikov::readNumber(std::cin, pivot.x) || !teplikov::readNumber(std::cin, pivot.y)
        || !teplikov::readNumber(std::cin, factor) || (factor <= 0.0))
    {
      std::cerr << "Expected two finite coordinates and a finite positive scale factor.\n";
      return 1;
    }

    try
    {
      teplikov::scaleShapes(shapes, count, pivot, factor);
      std::cout << "After scaling\n";
      teplikov::printShapes(shapes, count);
      std::cout.flush();
    }
    catch (const std::overflow_error& error)
    {
      std::cerr << error.what() << '\n';
      return 1;
    }
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 2;
  }
  return 0;
}

bool teplikov::readNumber(std::istream& input, double& value)
{
  std::string token;
  if (!(input >> token))
  {
    return false;
  }
  std::istringstream number(token);
  return (number >> value) && number.eof() && std::isfinite(value);
}

void teplikov::scaleShapes(Shape* const* shapes, std::size_t count, const point_t& pivot, double factor)
{
  const double identity = 1.0;
  if (factor == identity)
  {
    return;
  }

  for (std::size_t index = 0; index < count; ++index)
  {
    Shape& shape = *shapes[index];
    const point_t before = shape.getFrameRect().pos;
    const point_t target{std::fma(factor, before.x - pivot.x, pivot.x), std::fma(factor, before.y - pivot.y, pivot.y)};

    shape.scale(factor);
    const point_t after = shape.getFrameRect().pos;
    shape.move(target.x - after.x, target.y - after.y);
  }
}

void teplikov::printShapes(const Shape* const* shapes, std::size_t count)
{
  const double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - half * first.width;
  double right = first.pos.x + half * first.width;
  double bottom = first.pos.y - half * first.height;
  double top = first.pos.y + half * first.height;
  double total_area = 0.0;

  for (std::size_t index = 0; index < count; ++index)
  {
    const Shape& shape = *shapes[index];
    const double area = shape.getArea();
    const rectangle_t frame = shape.getFrameRect();
    total_area += area;
    left = std::min(left, frame.pos.x - half * frame.width);
    right = std::max(right, frame.pos.x + half * frame.width);
    bottom = std::min(bottom, frame.pos.y - half * frame.height);
    top = std::max(top, frame.pos.y + half * frame.height);

    if (!std::isfinite(total_area) || (area == 0.0))
    {
      throw std::overflow_error("Scaled area is outside the representable range.");
    }
    std::cout << "Shape " << index + 1 << " area: " << area << '\n';
    std::cout << "Frame: ";
    printFrameRect(frame);
  }

  const rectangle_t overall{right - left, top - bottom, {half * left + half * right, half * bottom + half * top}};
  std::cout << "Total area: " << total_area << "\nOverall frame: ";
  printFrameRect(overall);
}

void teplikov::printFrameRect(const rectangle_t& frame)
{
  if (!std::isfinite(frame.width) || !std::isfinite(frame.height) || !std::isfinite(frame.pos.x)
      || !std::isfinite(frame.pos.y))
  {
    throw std::overflow_error("Frame is outside the representable range.");
  }
  std::cout << "width=" << frame.width << " height=" << frame.height << " center=(" << frame.pos.x << ", "
            << frame.pos.y << ")\n";
}
