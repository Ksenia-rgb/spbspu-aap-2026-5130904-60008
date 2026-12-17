#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"

namespace kovalev
{
  const double MULT = 0.5;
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
  const char* const SEP = ", ";
  const char* const INVALID_INPUT = "ERROR: expected three numbers: x y k (k > 0)";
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
  Rectangle rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_CENTER);
  Square square(SQUARE_SIDE, SQUARE_CENTER);
  Diamond diamond(DIAMOND_HORIZONTAL, DIAMOND_VERTICAL, DIAMOND_CENTER);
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
    throw std::invalid_argument(INVALID_INPUT);
  }
  const int next = std::cin.peek();
  if ((next != std::istream::traits_type::eof()) && !std::isspace(next))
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
  if (k <= 0.0)
  {
    throw std::invalid_argument(INVALID_INPUT);
  }
}

void kovalev::scaleAll(Shape* const* shapes, std::size_t count, point_t pivot, double k)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t before = shapes[i]->getFrameRect().pos;
    const point_t target = {
      pivot.x + k * (before.x - pivot.x),
      pivot.y + k * (before.y - pivot.y)};
    shapes[i]->scale(k);
    const point_t after = shapes[i]->getFrameRect().pos;
    shapes[i]->move(target.x - after.x, target.y - after.y);
  }
<<<<<<< HEAD
  const point_t before = shape.getFrameRect().pos;
  const point_t target = {
      pivot.x + k * (before.x - pivot.x),
      pivot.y + k * (before.y - pivot.y)};
  shape.scale(k);
  const point_t after = shape.getFrameRect().pos;
  shape.move(target.x - after.x, target.y - after.y);
=======
>>>>>>> 9d28703 (Fix according CG#4)
}

void kovalev::printFrame(rectangle_t frame)
{
  std::cout << '(' << frame.width << SEP << frame.height << SEP;
  std::cout << frame.pos.x << SEP << frame.pos.y << ')';
}

void kovalev::printTotalFrame(const Shape* const* shapes, std::size_t count)
{
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width * MULT;
  double right = first.pos.x + first.width * MULT;
  double bottom = first.pos.y - first.height * MULT;
  double top = first.pos.y + first.height * MULT;
  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double frameLeft = frame.pos.x - frame.width * MULT;
    const double frameRight = frame.pos.x + frame.width * MULT;
    const double frameBottom = frame.pos.y - frame.height * MULT;
    const double frameTop = frame.pos.y + frame.height * MULT;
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
  const point_t center = {(left + right) * MULT, (bottom + top) * MULT};
  std::cout << "TOTAL frame=";
  printFrame(rectangle_t{right - left, top - bottom, center});
  std::cout << '\n';
}

void kovalev::printShapes(const Shape* const* shapes, std::size_t count)
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    total_area += area;
    std::cout << NUMBER_ONE + i << ": area=" << area << " frame=";
    printFrame(shapes[i]->getFrameRect());
    std::cout << '\n';
  }
  std::cout << "TOTAL area=" << total_area << '\n';
  printTotalFrame(shapes, count);
}
