#include "bubble.hpp"
#include "circle.hpp"
#include "shape.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace
{
  using namespace alimuradov;

  constexpr double two = 2.0;

  constexpr double circle1_radius = 2.0;
  constexpr point_t circle2_pos = {10.0, -2.0};
  constexpr double circle2_radius = 1.5;
  constexpr point_t bubble1_center = {-5.0, 5.0};
  constexpr double bubble1_radius = 3.0;
  constexpr point_t bubble1_inner = {-4.0, 5.0};
  constexpr point_t bubble2_center = {-8.0, -6.0};
  constexpr double bubble2_radius = 2.0;
  constexpr point_t bubble2_inner = {-7.5, -6.0};

  void printShapeInfo(const Shape & shape)
  {
    const rectangle_t fr = shape.getFrameRect();
    std::cout << "  area      = " << shape.getArea() << "\n"
              << "  frameRect = { w = " << fr.width << ", h = " << fr.height << ", pos = (" << fr.pos.x << "; "
              << fr.pos.y << ") }\n";
  }

  double totalArea(Shape * const * shapes, std::size_t n)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < n; ++i)
    {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t commonFrameRect(Shape * const * shapes, std::size_t n)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / two;
    double max_x = first.pos.x + first.width / two;
    double min_y = first.pos.y - first.height / two;
    double max_y = first.pos.y + first.height / two;
    for (std::size_t i = 1; i < n; ++i)
    {
      const rectangle_t fr = shapes[i]->getFrameRect();
      const double left = fr.pos.x - fr.width / two;
      const double right = fr.pos.x + fr.width / two;
      const double bottom = fr.pos.y - fr.height / two;
      const double top = fr.pos.y + fr.height / two;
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
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
  }

  void scaleAll(Shape ** shapes, std::size_t n, const point_t & p, double k)
  {
    for (std::size_t i = 0; i < n; ++i)
    {
      const rectangle_t fr = shapes[i]->getFrameRect();
      const point_t old_center = fr.pos;
      shapes[i]->move(p);
      shapes[i]->scale(k);
      const point_t new_center = {p.x + (old_center.x - p.x) * k, p.y + (old_center.y - p.y) * k};
      shapes[i]->move(new_center);
    }
  }

  void printAll(Shape ** shapes, std::size_t n)
  {
    for (std::size_t i = 0; i < n; ++i)
    {
      std::cout << "#" << (i + 1) << ":\n";
      printShapeInfo(*shapes[i]);
    }
    std::cout << "Total area      = " << totalArea(shapes, n) << "\n";
    const rectangle_t cf = commonFrameRect(shapes, n);
    std::cout << "Common frameRect = { w = " << cf.width << ", h = " << cf.height << ", pos = (" << cf.pos.x << "; "
              << cf.pos.y << ") }\n";
  }
}

int main()
{
  Circle c1(circle1_radius);
  Circle c2(circle2_pos, circle2_radius);
  Bubble b1(bubble1_center, bubble1_radius, bubble1_inner);
  Bubble b2(bubble2_center.x, bubble2_center.y, bubble2_radius, bubble2_inner.x, bubble2_inner.y);

  Shape * shapes[] = {&c1, &c2, &b1, &b2};
  const std::size_t n = sizeof(shapes) / sizeof(shapes[0]);

  std::cout << std::fixed << std::setprecision(4);
  std::cout << "=== BEFORE SCALING ===\n";
  printAll(shapes, n);

  point_t p{};
  double k = 0.0;
  std::cout << "\nEnter scaling point (x y): ";
  if (!(std::cin >> p.x >> p.y))
  {
    std::cerr << "Error: invalid input for point\n";
    return 1;
  }
  std::cout << "Enter scaling coefficient: ";
  if (!(std::cin >> k))
  {
    std::cerr << "Error: invalid input for coefficient\n";
    return 1;
  }
  if (!std::isfinite(k) || k <= 0.0)
  {
    std::cerr << "Error: scaling coefficient must be positive\n";
    return 1;
  }

  try
  {
    scaleAll(shapes, n, p, k);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error during scaling: " << e.what() << "\n";
    return 1;
  }

  std::cout << "\n=== AFTER SCALING ===\n";
  printAll(shapes, n);

  return 0;
}
