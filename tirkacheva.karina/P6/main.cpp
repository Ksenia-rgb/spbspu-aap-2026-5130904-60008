#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"
#include "composite-shape.hpp"
#include "polymorphic-composite.hpp"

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
  constexpr double inner_rect_width = 1.0;
  constexpr double inner_rect_height = 2.5;
  constexpr double inner_xq_side = 2.0;
  constexpr double outer_rect_width = 2.0;
  constexpr double outer_rect_height = 1.5;
  const point_t inner_rect_pos = {6.0, -1.0};
  const point_t inner_xq_pos = {7.5, -2.5};
  const point_t outer_rect_pos = {5.0, 2.0};

  void solve();
  void scaleAll(CompositeShape&, point_t, double);
  void printTotalFrame(const CompositeShape&);
  void printInfo(const CompositeShape&);
}

int main()
{
  try
  {
    tirkacheva::solve();
  }
  catch (const std::exception& ex)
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
    CompositeShape shapes;
    shapes.append(Rectangle(rect1_width, rect1_height, rect1_pos));
    shapes.append(Rectangle(rect2_width, rect2_height, rect2_pos));
    shapes.append(Xquare(xq1_side, xq1_pos));
    shapes.append(Xquare(xq2_side, xq2_pos));

    PolyComposite inner;
    inner.append(Rectangle(inner_rect_width, inner_rect_height, inner_rect_pos));
    inner.append(Xquare(inner_xq_side, inner_xq_pos));
    PolyComposite outer;
    outer.append(Rectangle(outer_rect_width, outer_rect_height, outer_rect_pos));
    outer.append(static_cast< const Shape& >(inner));
    shapes.append(static_cast< const Shape& >(outer));

    std::cout << "Before:\n";
    printInfo(shapes);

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
    scaleAll(shapes, {x, y}, k);

    std::cout << "After:\n";
    printInfo(shapes);
  }

  void scaleAll(CompositeShape& shapes, point_t point, double k)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleFromPoint(shapes.get(i), point, k);
    }
  }

  void printTotalFrame(const CompositeShape& shapes)
  {
    rectangle_t frame = shapes.first().getFrameRect();
    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      frame = unionFrame(frame, shapes.get(i).getFrameRect());
    }
    std::cout << "\tTotal frame: ";
    printFrame(frame);
  }

  void printInfo(const CompositeShape& shapes)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.get(i).getArea();
      total_area += area;
      std::cout << "\t" << i + 1 << " area = " << area << ".\n";
    }
    std::cout << "\tTotal area = " << total_area << ".\n\n";
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      printFrame(shapes.get(i).getFrameRect());
    }
    printTotalFrame(shapes);
    std::cout << "\n";
  }
}
