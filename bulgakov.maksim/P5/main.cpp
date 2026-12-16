#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "diamond.hpp"
#include "quare.hpp"

namespace bulgakov
{
  constexpr double kTwo = 2.0;

  void requirePositive(double value, const char *message)
  {
    if (!std::isfinite(value) || value <= 0.0)
    {
      throw std::invalid_argument(message);
    }
  }

  void requirePoint(bulgakov::point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
  }

  bulgakov::rectangle_t getTotalFrame(
      bulgakov::Shape *shapes[], std::size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("Cannot frame an empty collection");
    }

    const bulgakov::rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / kTwo;
    double right = first.pos.x + first.width / kTwo;
    double bottom = first.pos.y - first.height / kTwo;
    double top = first.pos.y + first.height / kTwo;

    for (std::size_t i = 1; i < count; ++i)
    {
      const bulgakov::rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / kTwo);
      right = std::max(right, frame.pos.x + frame.width / kTwo);
      bottom = std::min(bottom, frame.pos.y - frame.height / kTwo);
      top = std::max(top, frame.pos.y + frame.height / kTwo);
    }

    return bulgakov::rectangle_t{
      right - left,
      top - bottom,
      bulgakov::point_t{(left + right) / kTwo, (bottom + top) / kTwo}
    };
  }

  void scaleAbout(bulgakov::Shape &shape, bulgakov::point_t pivot, double k)
  {
    requirePoint(pivot);
    requirePositive(k, "Scale must be positive and finite");

    const bulgakov::point_t before = shape.getFrameRect().pos;
    const bulgakov::point_t target{
      pivot.x + k * (before.x - pivot.x),
      pivot.y + k * (before.y - pivot.y)
    };

    shape.scale(k);
    const bulgakov::point_t after = shape.getFrameRect().pos;
    shape.move(target.x - after.x, target.y - after.y);
  }

  void scaleAll(
      bulgakov::Shape *shapes[], std::size_t count,
      bulgakov::point_t pivot, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleAbout(*shapes[i], pivot, k);
    }
  }

  void printFrame(bulgakov::rectangle_t frame)
  {
    std::cout << '(' << frame.width << ", "
              << frame.height << ", "
              << frame.pos.x << ", "
              << frame.pos.y << ')';
  }

  void printShapes(bulgakov::Shape *shapes[], std::size_t count)
  {
    double totalArea = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      totalArea += area;

      std::cout << i + 1
                << ": area=" << area
                << " frame=";
      printFrame(shapes[i]->getFrameRect());
      std::cout << '\n';
    }

    std::cout << "TOTAL area=" << totalArea << " frame=";
    printFrame(getTotalFrame(shapes, count));
    std::cout << '\n';
  }
}

int main()
{
  try
  {
    bulgakov::Rectangle rectangle(
      4.0, 2.0, bulgakov::point_t{0.0, 0.0});

    bulgakov::Diamond diamond(
      6.0, 4.0, bulgakov::point_t{2.0, 1.0});

    bulgakov::Quare quare(
      3.0, bulgakov::point_t{-1.0, 0.5});

    bulgakov::Shape *shapes[] = {
      &rectangle, &diamond, &quare
    };
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "BEFORE\n";
    printShapes(shapes, count);

    bulgakov::point_t pivot{};
    double k = 0.0;

    if (!(std::cin >> pivot.x >> pivot.y >> k))
    {
      std::cerr << "ERROR: expected three numbers: x y k\n";
      return 1;
    }

    char tail = '\0';
    while (std::cin.get(tail) && tail != '\n')
    {
      if (!std::isspace(static_cast<unsigned char>(tail)))
      {
        throw std::invalid_argument(
          "Unexpected characters after scale");
      }
    }

    scaleAll(shapes, count, pivot, k);b
    std::cout << "AFTER\n";
    printShapes(shapes, count);
  }
  catch (const std::exception &error)
  {
    std::cerr << "ERROR: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
