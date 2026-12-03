#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "xquare.hpp"

namespace babikov
{
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double xquare_side = 3.2;

  const point_t rectangle_center = {1.0, 1.0};
  const point_t xquare_center = {0.0, 3.0};

  constexpr double two = 2.0;

  void scaleFromPoint(Shape& shape, const point_t& point, double coefficient);
  void scaleAll(Shape** shapes, std::size_t count, const point_t& point, double coefficient);

  void printFrame(const Shape& shape);
  void printTotalFrame(Shape** shapes, std::size_t count);
  void printShapes(Shape** shapes, std::size_t count);
  void solve();
} // namespace babikov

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
    Rectangle rectangle(rectangle_width, rectangle_height, rectangle_center);
    Xquare xquare(xquare_side, xquare_center);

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

    if (!std::cin.eof() || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(coefficient) || coefficient <= 0.0)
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

    const double new_x = point.x + coefficient * (frame.pos.x - point.x);
    const double new_y = point.y + coefficient * (frame.pos.y - point.y);

    if (!std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Invalid resulting coordinates");
    }

    shape.scale(coefficient);
    shape.move({new_x, new_y});
  }

  void scaleAll(Shape** shapes, std::size_t count, const point_t& point, double coefficient)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], point, coefficient);
    }
  }

  void printFrame(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }

  void printTotalFrame(Shape** shapes, std::size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("No shapes to calculate");
    }

    rectangle_t frame = shapes[0]->getFrameRect();

    double min_x = frame.pos.x - frame.width / two;
    double max_x = frame.pos.x + frame.width / two;
    double min_y = frame.pos.y - frame.height / two;
    double max_y = frame.pos.y + frame.height / two;

    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();

      const double left = frame.pos.x - frame.width / two;
      const double right = frame.pos.x + frame.width / two;
      const double bottom = frame.pos.y - frame.height / two;
      const double top = frame.pos.y + frame.height / two;

      if (left < min_x)
      {
        min_x = left;
      }

      if (right > max_x)
      {
        max_x = right;
      }

      if (bottom < min_y)
      {
        min_y = bottom;
      }

      if (top > max_y)
      {
        max_y = top;
      }
    }

    std::cout << "Total frame: width = " << max_x - min_x << ", height = " << max_y - min_y << ", center = ("
              << (min_x + max_x) / two << ", " << (min_y + max_y) / two << ")\n";
  }

  void printShapes(Shape** shapes, std::size_t count)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\nShape " << i + 1 << ":\n";
      std::cout << "Area = " << shapes[i]->getArea() << '\n';

      total_area += shapes[i]->getArea();

      std::cout << "Frame: ";
      printFrame(*shapes[i]);
    }

    std::cout << "\nTotal area = " << total_area << '\n';
    printTotalFrame(shapes, count);
  }
}
