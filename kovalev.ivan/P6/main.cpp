#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include "composite-shape.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"

namespace kovalev
{
  const double RECTANGLE_WIDTH = 4.0;
  const double RECTANGLE_HEIGHT = 2.0;
  const double SQUARE_SIDE = 3.0;
  const double DIAMOND_HORIZONTAL = 8.0;
  const double DIAMOND_VERTICAL = 4.0;
  const point_t RECTANGLE_CENTER = {2.0, 1.0};
  const point_t SQUARE_CENTER = {-2.0, 3.0};
  const point_t DIAMOND_CENTER = {-3.0, -2.0};
  const int INVALID_ARGUMENT = 1;
  const int SYSTEM_ERROR = 2;
  const std::size_t NUMBER_ONE = 1;
  const char* const INVALID_INPUT = "expected three../P6/composite-shape.hpp numbers: x y k";
  void run();
  void readNumber(double& value);
  void readScaling(point_t& pivot, double& k);
  void scaleAroundPoint(Shape& shape, point_t pivot, double k);
  void printFrame(rectangle_t frame);
  void printComposite(const CompositeShape& composite);
}

int main()
{
  try
  {
    kovalev::run();
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what() << '\n';
    return kovalev::INVALID_ARGUMENT;
  }
  catch (const std::exception& error)
  {
    std::cerr << "ERROR: " << error.what() << '\n';
    return kovalev::SYSTEM_ERROR;
  }
  return 0;
}

void kovalev::run()
{
  CompositeShape composite;
  composite.append(new Rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_CENTER));
  composite.append(new Square(SQUARE_SIDE, SQUARE_CENTER));
  composite.append(new Diamond(DIAMOND_HORIZONTAL, DIAMOND_VERTICAL, DIAMOND_CENTER));
  std::cout << "BEFORE\n";
  printComposite(composite);
  point_t pivot = {0.0, 0.0};
  double k = 0.0;
  readScaling(pivot, k);
  scaleAroundPoint(composite, pivot, k);
  std::cout << "AFTER\n";
  printComposite(composite);
}

void kovalev::readNumber(double& value)
{
  if (!(std::cin >> value) || !std::isfinite(value))
  {
    throw std::invalid_argument(INVALID_INPUT);
  }
  const int next = std::cin.peek();
  if ((next != std::istream::traits_type::eof()) && !std::isspace(static_cast< unsigned char >(next)))
  {
    throw std::invalid_argument(INVALID_INPUT);
  }
}

void kovalev::readScaling(point_t& pivot, double& k)
{
  readNumber(pivot.x);
  readNumber(pivot.y);
  readNumber(k);
  char symbol = '\0';
  while (std::cin.get(symbol) && (symbol != '\n'))
  {
    if (!std::isspace(static_cast< unsigned char >(symbol)))
    {
      throw std::invalid_argument(INVALID_INPUT);
    }
  }
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument(INVALID_INPUT);
  }
}

void kovalev::scaleAroundPoint(Shape& shape, point_t pivot, double k)
{
  if (!std::isfinite(pivot.x) || !std::isfinite(pivot.y) || !std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument(INVALID_INPUT);
  }
  const point_t before = shape.getFrameRect().pos;
  const point_t target =
  {
    pivot.x + k * (before.x - pivot.x),
    pivot.y + k * (before.y - pivot.y)
  };
  shape.scale(k);
  const point_t after = shape.getFrameRect().pos;
  shape.move(target.x - after.x, target.y - after.y);
}

void kovalev::printFrame(rectangle_t frame)
{
  std::cout << '(' << frame.width << "," << frame.height << ",";
  std::cout << frame.pos.x << "," << frame.pos.y << ')';
}

void kovalev::printComposite(const CompositeShape& composite)
{
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    const Shape* shape = composite.at(i);
    std::cout << NUMBER_ONE + i << ": area=" << shape->getArea() << " frame=";
    printFrame(shape->getFrameRect());
    std::cout << '\n';
  }
  std::cout << "area=" << composite.getArea() << '\n';
  std::cout << "Total frame=";
  printFrame(composite.getFrameRect());
  std::cout << '\n';
}
