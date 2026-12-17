#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "composite.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace alimuradov
{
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
  constexpr point_t rect_pos = {3.0, 4.0};
  constexpr double rect_width = 4.0;
  constexpr double rect_height = 2.0;

  void printShapeInfo(const Shape &shape, std::ostream &os)
  {
    const rectangle_t fr = shape.getFrameRect();
    os << "  area      = " << shape.getArea() << "\n";
    os << "  frameRect = { w = " << fr.width << ", h = " << fr.height;
    os << ", pos = (" << fr.pos.x << "; " << fr.pos.y << ") }\n";
  }

  void printComposite(const Composite &c, std::ostream &os)
  {
    os << "Composite size = " << c.size() << ", capacity = " << c.capacity() << "\n";
    for (std::size_t i = 0; i < c.size(); ++i)
    {
      os << "  #" << (i + 1) << ":\n";
      printShapeInfo(c.at(i), os);
    }
    os << "  TOTAL area     = " << c.getArea() << "\n";
    const rectangle_t fr = c.getFrameRect();
    os << "  Common frameRect = { w = " << fr.width << ", h = " << fr.height;
    os << ", pos = (" << fr.pos.x << "; " << fr.pos.y << ") }\n";
  }

  void scaleAll(Composite &c, const point_t &p, double k)
  {
    for (std::size_t i = 0; i < c.size(); ++i)
    {
      Shape &s = c.at(i);
      const rectangle_t before = s.getFrameRect();
      const point_t center_before = before.pos;
      s.scale(k);
      const rectangle_t after = s.getFrameRect();
      const point_t target = {p.x + k * (center_before.x - p.x), p.y + k * (center_before.y - p.y)};
      s.move(target.x - after.pos.x, target.y - after.pos.y);
    }
  }
}

int main()
{
  using namespace alimuradov;

  const Circle c1(circle1_radius);
  const Circle c2(circle2_pos, circle2_radius);
  const Bubble b1(bubble1_center, bubble1_radius, bubble1_inner);
  const Bubble b2(bubble2_center, bubble2_radius, bubble2_inner);
  const Rectangle r1(rect_width, rect_height, rect_pos);

  Composite comp;
  comp.append(c1);
  comp.append(c2);
  comp.preappend(b1);
  comp.append(b2);
  comp.add(r1, 2);
  comp.add(Circle(1.0), 2);

  std::cout << std::fixed << std::setprecision(4);
  std::cout << "=== BEFORE SCALING ===\n";
  printComposite(comp, std::cout);

  point_t p{};
  double k = 0.0;
  std::cout << "\nEnter scaling point (x y): ";
  if (!(std::cin >> p.x >> p.y))
  {
    std::cerr << "Error: invalid input for point\n";
    return 1;
  }
  std::cout << "Enter scaling coefficient: ";
  std::string k_token;
  if (!(std::cin >> k_token))
  {
    std::cerr << "Error: invalid input for coefficient\n";
    return 1;
  }
  std::size_t parsed = 0;
  try
  {
    k = std::stod(k_token, &parsed);
  }
  catch (...)
  {
    std::cerr << "Error: invalid input for coefficient\n";
    return 1;
  }
  if (parsed != k_token.size() || !std::isfinite(k) || k <= 0.0)
  {
    std::cerr << "Error: scaling coefficient must be a positive finite number\n";
    return 1;
  }

  try
  {
    scaleAll(comp, p, k);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error during scaling: " << e.what() << "\n";
    return 1;
  }

  std::cout << "\n=== AFTER SCALING ===\n";
  printComposite(comp, std::cout);

  Composite copy = comp;
  copy.dropFirst();
  copy.dropLast();
  std::cout << "\n=== COPY AFTER dropFirst/dropLast ===\n";
  printComposite(copy, std::cout);

  return 0;
}
