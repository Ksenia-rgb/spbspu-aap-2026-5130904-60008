#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "../common/diamond.hpp"

#include <cstddef>
#include <math.h>

#include <exception>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cctype>

using namespace kovalenko;

namespace kovalenko
{
  constexpr double half = 0.5;
}

void printInfo(Shape** shapes, std::size_t count, const char* title)
{
  std::cout << title << "\n";
  double total_area = 0.0;

  double min_x = 0, max_x = 0, min_y = 0, max_y = 0;
  if (count > 0)
  {
    rectangle_t const firstRect = shapes[0]->getFrameRect();
    min_x = firstRect.pos.x - firstRect.width * half;
    max_x = firstRect.pos.x + firstRect.width * half;
    min_y = firstRect.pos.y - firstRect.height * half;
    max_y = firstRect.pos.y + firstRect.height * half;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    double const area = shapes[i]->getArea();
    total_area += area;

    rectangle_t const rect = shapes[i]->getFrameRect();

    std::cout << i + 1 << ": area=" << area << " frame=(" << rect.width << ", " << rect.height << ", " << rect.pos.x
              << ", " << rect.pos.y << ")\n";

    double const left = rect.pos.x - rect.width * half;
    double const right = rect.pos.x + rect.width * half;
    double const bottom = rect.pos.y - rect.height * half;
    double const top = rect.pos.y + rect.height * half;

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

  std::cout << "TOTAL area=" << total_area << " frame=(" << (max_x - min_x) << ", " << (max_y - min_y) << ", "
            << ((min_x + max_x) * half) << ", " << ((min_y + max_y) * half) << ")\n\n";
}

void scaleFigures(Shape** shapes, std::size_t count, const point_t& pivot, double k)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    point_t const center = shapes[i]->getFrameRect().pos;
    point_t pos2;
    pos2.x = pivot.x + k * (center.x - pivot.x);
    pos2.y = pivot.y + k * (center.y - pivot.y);
    shapes[i]->scale(k);
    shapes[i]->move(pos2);
  }
}

int main()
{
  try
  {
    constexpr double rectWidth = 4.0;
    constexpr double rectHeight = 2.0;
    constexpr point_t rectCenter{2.0, 1.0};

    constexpr double squareSide = 3.0;
    constexpr point_t squareCenter{0.0, 0.0};

    constexpr double diamondHorizDiag = 4.0;
    constexpr double diamondVertDiag = 6.0;
    constexpr point_t diamondCenter{-2.0, -2.0};

    Rectangle rect(rectWidth, rectHeight, rectCenter);
    Square sq(squareSide, squareCenter);
    Diamond dia(diamondHorizDiag, diamondVertDiag, diamondCenter);

    Shape* shapes[] = {&rect, &sq, &dia};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::fixed << std::setprecision(2);
    printInfo(shapes, count, "BEFORE");

    point_t pivot;
    double k = NAN;

    std::cout << "Enter pivot point (x y) and scale factor (k): ";
    if (!(std::cin >> pivot.x >> pivot.y >> k))
    {
      std::cerr << "ERROR: Invalid input format. Expected: x y k\n";
      return 1;
    }

    char tail = 0;
    while (std::cin.get(tail) && tail != '\n')
    {
      if (!std::isspace(static_cast< unsigned char >(tail)))
      {
        std::cerr << "ERROR: Unexpected characters after input.\n";
        return 1;
      }
    }

    if (k <= 0.0 || !std::isfinite(k) || !std::isfinite(pivot.x) || !std::isfinite(pivot.y))
    {
      std::cerr << "ERROR: Scale factor must be positive and finite. Coordinates must be finite.\n";
      return 1;
    }

    scaleFigures(shapes, count, pivot, k);
    printInfo(shapes, count, "AFTER");
  }
  catch (const std::exception& e)
  {
    std::cerr << "ERROR: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
