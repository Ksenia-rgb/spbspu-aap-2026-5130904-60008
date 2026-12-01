#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cmath>
#include "shape.hpp"
#include "circle.hpp"
#include "bubble.hpp"

namespace
{
  using namespace alimuradov;

  void printShapeInfo(const Shape & shape, const char * name)
  {
    const rectangle_t fr = shape.getFrameRect();
    std::cout << name << ":\n"
              << "  area      = " << shape.getArea() << "\n"
              << "  frameRect = { w = " << fr.width
              << ", h = " << fr.height
              << ", pos = (" << fr.pos.x << "; " << fr.pos.y << ") }\n";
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
    rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;
    for (std::size_t i = 1; i < n; ++i)
    {
      const rectangle_t fr = shapes[i]->getFrameRect();
      const double l = fr.pos.x - fr.width / 2.0;
      const double r = fr.pos.x + fr.width / 2.0;
      const double b = fr.pos.y - fr.height / 2.0;
      const double t = fr.pos.y + fr.height / 2.0;
      if (l < minX) minX = l;
      if (r > maxX) maxX = r;
      if (b < minY) minY = b;
      if (t > maxY) maxY = t;
    }
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void scaleAll(Shape ** shapes, std::size_t n, const point_t & p, double k)
  {
    for (std::size_t i = 0; i < n; ++i)
    {
      const rectangle_t fr = shapes[i]->getFrameRect();
      const point_t oldCenter = fr.pos;
      shapes[i]->move(p);
      shapes[i]->scale(k);
      const point_t newCenter = {p.x + (oldCenter.x - p.x) * k,
                                 p.y + (oldCenter.y - p.y) * k};
      shapes[i]->move(newCenter);
    }
  }

  void printAll(Shape ** shapes, std::size_t n)
  {
    const char * names[] = {"Circle", "Bubble"};
    for (std::size_t i = 0; i < n; ++i)
    {
      printShapeInfo(*shapes[i], names[i]);
    }
    std::cout << "Total area      = " << totalArea(shapes, n) << "\n";
    const rectangle_t cf = commonFrameRect(shapes, n);
    std::cout << "Common frameRect = { w = " << cf.width
              << ", h = " << cf.height
              << ", pos = (" << cf.pos.x << "; " << cf.pos.y << ") }\n";
  }
}

int main()
{
  Circle c1(2.0);
  Circle c2({10.0, -2.0}, 1.5);
  Bubble b1({-5.0, 5.0}, 3.0, {-4.0, 5.0});
  Bubble b2(-8.0, -6.0, 2.0, -7.5, -6.0);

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
