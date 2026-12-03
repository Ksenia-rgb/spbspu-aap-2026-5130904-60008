#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "diamond.hpp"
#include "rectangle.hpp"
#include "square.hpp"

namespace kovalev
{
  const double half = 0.5;
  const double rectWidth = 4.0;
  const double rectHeight = 2.0;
  const double squareSide = 3.0;
  const double diamondHorizontal = 6.0;
  const double diamondVertical = 4.0;
  const point_t rectCenter = {2.0, 1.0};
  const point_t squareCenter = {-2.0, 3.0};
  const point_t diamondCenter = {-3.0, -2.0};
  const int invalidArgumentCode = 1;
  const int internalErrorCode = 2;
  const std::size_t firstNumber = 1;
  const char* const separator = ", ";
  const char* const invalidInput = "ERROR: expected three numbers: x y k (k > 0)";

  void run();
  void readNumber(double& value);
  void readScaling(point_t& pivot, double& k);
  void scaleAll(Shape* const* shapes, std::size_t count, point_t pivot, double k);
  void printFrame(rectangle_t frame);
  void printTotalFrame(const Shape* const* shapes, std::size_t count);
  void printShapes(const Shape* const* shapes, std::size_t count);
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
    return kovalev::invalidArgumentCode;
  }
  catch (const std::exception& error)
  {
    std::cerr << "ERROR: " << error.what() << '\n';
    return kovalev::internalErrorCode;
  }
  return 0;
}

void kovalev::run()
{
  Rectangle rectangle(rectWidth, rectHeight, rectCenter);
  Square square(squareSide, squareCenter);
  Diamond diamond(diamondHorizontal, diamondVertical, diamondCenter);
  Shape* const shapes[] = {&rectangle, &square, &diamond};
  const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

  std::cout << "BEFORE\n";
  printShapes(shapes, count);

  point_t pivot = {0.0, 0.0};
  double k = 0.0;
  readScaling(pivot, k);
  scaleAll(shapes, count, pivot, k);
  std::cout << "AFTER\n";
  printShapes(shapes, count);
}

void kovalev::readNumber(double& value)
{
  if (!(std::cin >> value))
  {
    throw std::invalid_argument(invalidInput);
  }
  const int next = std::cin.peek();
  if ((next != std::istream::traits_type::eof()) && !std::isspace(next))
  {
    throw std::invalid_argument(invalidInput);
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
      throw std::invalid_argument(invalidInput);
    }
  }
  if (k <= 0.0)
  {
    throw std::invalid_argument(invalidInput);
  }
}

void kovalev::scaleAll(Shape* const* shapes, std::size_t count, point_t pivot, double k)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t before = shapes[i]->getFrameRect().pos;
    const point_t target = {pivot.x + k * (before.x - pivot.x), pivot.y + k * (before.y - pivot.y)};
    shapes[i]->scale(k);
    const point_t after = shapes[i]->getFrameRect().pos;
    shapes[i]->move(target.x - after.x, target.y - after.y);
  }
}

void kovalev::printFrame(rectangle_t frame)
{
  std::cout << '(' << frame.width << separator << frame.height << separator;
  std::cout << frame.pos.x << separator << frame.pos.y << ')';
}

void kovalev::printTotalFrame(const Shape* const* shapes, std::size_t count)
{
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width * half;
  double right = first.pos.x + first.width * half;
  double bottom = first.pos.y - first.height * half;
  double top = first.pos.y + first.height * half;
  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double frameLeft = frame.pos.x - frame.width * half;
    const double frameRight = frame.pos.x + frame.width * half;
    const double frameBottom = frame.pos.y - frame.height * half;
    const double frameTop = frame.pos.y + frame.height * half;
    if (frameLeft < left)
    {
      left = frameLeft;
    }
    if (frameRight > right)
    {
      right = frameRight;
    }
    if (frameBottom < bottom)
    {
      bottom = frameBottom;
    }
    if (frameTop > top)
    {
      top = frameTop;
    }
  }
  const point_t center = {(left + right) * half, (bottom + top) * half};
  std::cout << "TOTAL frame=";
  printFrame(rectangle_t{right - left, top - bottom, center});
  std::cout << '\n';
}

void kovalev::printShapes(const Shape* const* shapes, std::size_t count)
{
  double totalArea = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    totalArea += area;
    std::cout << firstNumber + i << ": area=" << area << " frame=";
    printFrame(shapes[i]->getFrameRect());
    std::cout << '\n';
  }
  std::cout << "TOTAL area=" << totalArea << '\n';
  printTotalFrame(shapes, count);
}
