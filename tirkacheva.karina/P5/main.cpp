#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include "base-types.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "xquare.hpp"

namespace tirkacheva
{
  const std::string inv_inp = "Invalid input";
  constexpr double two = 2.0;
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
  void scaleFromPoint(Shape&, point_t, double);
  void scaleAll(Shape* const*, std::size_t, point_t, double);
  void printFrame(const rectangle_t&);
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

  void scaleFromPoint(Shape& shape, point_t point, double k)
  {
    const point_t center = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move({point.x + k * (center.x - point.x), point.y + k * (center.y - point.y)});
  }

  void scaleAll(Shape* const* shapes, std::size_t count, point_t point, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], point, k);
    }
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << ".\n";
  }

  void printTotalFrame(Shape* const* shapes, std::size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double min_x = frame.pos.x - frame.width / two;
    double max_x = frame.pos.x + frame.width / two;
    double min_y = frame.pos.y - frame.height / two;
    double max_y = frame.pos.y + frame.height / two;
    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();
      const double frame_min_x = frame.pos.x - frame.width / two;
      const double frame_max_x = frame.pos.x + frame.width / two;
      const double frame_min_y = frame.pos.y - frame.height / two;
      const double frame_max_y = frame.pos.y + frame.height / two;
      min_x = (min_x < frame_min_x ? min_x : frame_min_x);
      max_x = (max_x > frame_max_x ? max_x : frame_max_x);
      min_y = (min_y < frame_min_y ? min_y : frame_min_y);
      max_y = (max_y > frame_max_y ? max_y : frame_max_y);
    }
    std::cout << "\tTotal frame: width = " << max_x - min_x;
    std::cout << ", height = " << max_y - min_y;
    std::cout << ", pos_x = " << (min_x + max_x) / two;
    std::cout << ", pos_y = " << (min_y + max_y) / two << ".\n";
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
