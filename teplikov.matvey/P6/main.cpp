#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"

#include "composite-shape.hpp"

namespace teplikov
{
  void printShapes(const Composite&);
  void scaleShapes(Composite&, const point_t&, double);
}

int main()
{
  try
  {
    const double two = 2.0;
    const double three = 3.0;
    const double four = 4.0;
    const teplikov::Rectangle rectangle({four, two, {1.0, two}});
    const teplikov::Circle circle({-two, 1.0}, two);
    const teplikov::Bubble bubble({four, -1.0}, three, {three, -1.0});

    teplikov::CompositeShape inner;
    inner.append(circle);
    inner.append(bubble);
    teplikov::CompositeShape outer;
    outer.append(rectangle);
    outer.append(static_cast< const teplikov::Shape& >(inner));
    teplikov::Composite shapes;
    shapes.append(circle);
    shapes.append(static_cast< const teplikov::Shape& >(outer));

    std::cout << "Before scaling\n";
    teplikov::printShapes(shapes);
    std::cout << "Enter pivot x, pivot y and a positive scale factor:\n";
    teplikov::point_t pivot{};
    double factor = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> factor) || !std::isfinite(pivot.x) || !std::isfinite(pivot.y)
        || !std::isfinite(factor) || (factor <= 0.0))
    {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }
    teplikov::scaleShapes(shapes, pivot, factor);
    std::cout << "After scaling\n";
    teplikov::printShapes(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 2;
  }
  return 0;
}

void teplikov::printShapes(const Composite& shapes)
{
  CompositeShape all;
  for (std::size_t index = 0; index < shapes.size(); ++index)
  {
    const Shape& shape = shapes.at(index);
    const rectangle_t frame = shape.getFrameRect();
    std::cout << "Shape " << index + 1 << " area: " << shape.getArea() << '\n';
    std::cout << "Frame: " << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
    all.append(shape);
  }
  const rectangle_t frame = all.getFrameRect();
  std::cout << "Total area: " << all.getArea() << '\n';
  std::cout << "Overall frame: " << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y
            << '\n';
}

void teplikov::scaleShapes(Composite& shapes, const point_t& pivot, double factor)
{
  for (std::size_t index = 0; index < shapes.size(); ++index)
  {
    Shape& shape = shapes.at(index);
    const point_t before = shape.getFrameRect().pos;
    const point_t target{pivot.x + factor * (before.x - pivot.x), pivot.y + factor * (before.y - pivot.y)};
    shape.scale(factor);
    const point_t after = shape.getFrameRect().pos;
    shape.move(target.x - after.x, target.y - after.y);
  }
}
