#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"

namespace tirkacheva
{
  const std::string inv_inp = "Invalid input";
  constexpr double rect1_width = 4.0;
  constexpr double rect1_height = 2.0;
  constexpr double rect2_width = 3.0;
  constexpr double rect2_height = 5.0;
  constexpr double xq1_side = 3.2;
  constexpr double xq2_side = 1.5;
  const point_t rect1_pos = {1.0, 1.0};
  const point_t rect2_pos = {-2.0, 0.5};
  const point_t xq1_pos = {0.0, 3.0};
  const point_t xq2_pos = {-4.0, -3.0};

  void solve();
  void scaleAll(Shape* const*, std::size_t, point_t, double);
  void printTotalFrame(Shape* const*, std::size_t);
  void printInfo(Shape* const*, std::size_t);
}

int main()
{
  try
  {
    tirkacheva::solve();
  }
  catch (const std::invalid_argument& ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }
  return 0;
}

namespace tirkacheva
{
  void solve()
  {
    Rectangle rect1(rect1_width, rect1_height, rect1_pos);
    Rectangle rect2(rect2_width, rect2_height, rect2_pos);
    Xquare xq1(xq1_side, xq1_pos);
    Xquare xq2(xq2_side, xq2_pos);
    Shape* shapes[] = {&rect1, &rect2, &xq1, &xq2};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before:\n";
    printInfo(shapes, count);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    std::cout << "Enter x y k: ";
    if (!(std::cin >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k))
    {
      throw std::invalid_argument(inv_inp);
    }
    std::string rest;
    std::getline(std::cin, rest);
    if (rest.find_first_not_of(" \t\r") != std::string::npos)
    {
      throw std::invalid_argument(inv_inp);
    }
    scaleAll(shapes, count, {x, y}, k);

    std::cout << "After:\n";
    printInfo(shapes, count);
  }

  void scaleAll(Shape* const* shapes, std::size_t count, point_t point, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], point, k);
    }
  }

  void printTotalFrame(Shape* const* shapes, std::size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    for (std::size_t i = 1; i < count; ++i)
    {
      frame = unionFrame(frame, shapes[i]->getFrameRect());
    }
    std::cout << "\tTotal frame: ";
    printFrame(frame);
  }

  void printInfo(Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "\t" << i + 1 << " area = " << area << ".\n";
    }
    std::cout << "\tTotal area = " << total_area << ".\n\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    printTotalFrame(shapes, count);
    std::cout << "\n";
  }
}
