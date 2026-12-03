#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "xquare.hpp"

namespace babikov
{
  constexpr double rectangleWidth = 4.0;
  constexpr double rectangleHeight = 2.0;
  constexpr double xquareSide = 3.2;

  const point_t rectangleCenter = {1.0, 1.0};
  const point_t xquareCenter = {0.0, 3.0};

  constexpr double two = 2.0;

  void scaleFromPoint(Shape& shape, const point_t& point, double coefficient);
  void scaleAll(Shape** shapes, std::size_t count,
                const point_t& point, double coefficient);

  void printFrame(const Shape& shape);
  void printTotalFrame(Shape** shapes, std::size_t count);
  void printShapes(Shape** shapes, std::size_t count);
  void solve();
}

int main()
{
  try
  {
    babikov::solve();
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

namespace babikov
{
  void solve()
  {
    Rectangle rectangle(rectangleWidth, rectangleHeight, rectangleCenter);
    Xquare xquare(xquareSide, xquareCenter);

    Shape* shapes[] = {&rectangle, &xquare};

    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    printShapes(shapes, count);

    double x = 0.0;
    double y = 0.0;
    double coefficient = 0.0;

    std::cout << "\nEnter scaling point coordinates and coefficient:\n";

    if (!(std::cin >> x >> y >> coefficient))
    {
      throw std::invalid_argument("Invalid input");
    }

    std::cin >> std::ws;

    if (!std::cin.eof() ||
        !std::isfinite(x) ||
        !std::isfinite(y) ||
        !std::isfinite(coefficient) ||
        coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    scaleAll(shapes, count, {x, y}, coefficient);

    std::cout << "\nAfter scaling:\n";
    printShapes(shapes, count);
  }

  void scaleFromPoint(Shape& shape, const point_t& point, double coefficient)
  {
    const rectangle_t frame = shape.getFrameRect();

    const double newX = point.x + coefficient * (frame.pos.x - point.x);
    const double newY = point.y + coefficient * (frame.pos.y - point.y);

    if (!std::isfinite(newX) || !std::isfinite(newY))
    {
      throw std::invalid_argument("Invalid resulting coordinates");
    }

    shape.scale(coefficient);
    shape.move({newX, newY});
  }

  void scaleAll(Shape** shapes, std::size_t count,
                const point_t& point, double coefficient)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], point, coefficient);
    }
  }

  void printFrame(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "width = " << frame.width
              << ", height = " << frame.height
              << ", center = (" << frame.pos.x
              << ", " << frame.pos.y << ")\n";
  }

  void printTotalFrame(Shape** shapes, std::size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("No shapes to calculate");
    }

    rectangle_t frame = shapes[0]->getFrameRect();

    double minX = frame.pos.x - frame.width / two;
    double maxX = frame.pos.x + frame.width / two;
    double minY = frame.pos.y - frame.height / two;
    double maxY = frame.pos.y + frame.height / two;

    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();

      const double left = frame.pos.x - frame.width / two;
      const double right = frame.pos.x + frame.width / two;
      const double bottom = frame.pos.y - frame.height / two;
      const double top = frame.pos.y + frame.height / two;

      if (left < minX)
      {
        minX = left;
      }

      if (right > maxX)
      {
        maxX = right;
      }

      if (bottom < minY)
      {
        minY = bottom;
      }

      if (top > maxY)
      {
        maxY = top;
      }
    }

    std::cout << "Total frame: width = " << maxX - minX
              << ", height = " << maxY - minY
              << ", center = (" << (minX + maxX) / two
              << ", " << (minY + maxY) / two << ")\n";
  }

  void printShapes(Shape** shapes, std::size_t count)
  {
    double totalArea = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\nShape " << i + 1 << ":\n";
      std::cout << "Area = " << shapes[i]->getArea() << '\n';

      totalArea += shapes[i]->getArea();

      std::cout << "Frame: ";
      printFrame(*shapes[i]);
    }

    std::cout << "\nTotal area = " << totalArea << '\n';
    printTotalFrame(shapes, count);
  }
}

