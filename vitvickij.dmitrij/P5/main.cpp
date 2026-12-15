#include "diamond.hpp"
#include "rectangle.hpp"
#include "square.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace
{
  void scaleAroundPoint(dmitrij::Shape & shape, const dmitrij::point_t & point, double factor)
  {
    const dmitrij::rectangle_t frame = shape.getFrameRect();
    const double dx = (factor - 1.0) * (frame.pos.x - point.x);
    const double dy = (factor - 1.0) * (frame.pos.y - point.y);

    shape.move(dx, dy);
    shape.scale(factor);
  }

  void printShape(const dmitrij::Shape & shape, int index)
  {
    const dmitrij::rectangle_t frame = shape.getFrameRect();
    std::cout << "Figure " << index + 1 << ":\n"
              << "  area: " << shape.getArea() << '\n'
              << "  frame rectangle: width = " << frame.width
              << ", height = " << frame.height
              << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printAll(dmitrij::Shape * const * shapes, int count)
  {
    double totalArea = 0.0;
    double minX = 0.0;
    double maxX = 0.0;
    double minY = 0.0;
    double maxY = 0.0;

    for (int i = 0; i < count; ++i)
    {
      printShape(*shapes[i], i);
      const dmitrij::rectangle_t frame = shapes[i]->getFrameRect();
      totalArea += shapes[i]->getArea();

      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

      if (i == 0)
      {
        minX = left;
        maxX = right;
        minY = bottom;
        maxY = top;
      }
      else
      {
        if (left < minX) minX = left;
        if (right > maxX) maxX = right;
        if (bottom < minY) minY = bottom;
        if (top > maxY) maxY = top;
      }
    }

    std::cout << "Total area: " << totalArea << '\n'
              << "Overall frame rectangle: width = " << maxX - minX
              << ", height = " << maxY - minY
              << ", center = (" << (minX + maxX) / 2.0
              << ", " << (minY + maxY) / 2.0 << ")\n";
  }
}

int main()
{
  try
  {
    dmitrij::Rectangle rectangle({0.0, 0.0}, 4.0, 2.0);
    dmitrij::Square square({3.0, 1.0}, 2.0);
    dmitrij::Diamond diamond({-2.0, 1.0}, 4.0, 2.0);

    dmitrij::Shape * shapes[] = {&rectangle, &square, &diamond};
    const int count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Before scaling:\n";
    printAll(shapes, count);

    dmitrij::point_t referencePoint{};
    double factor = 0.0;
    std::cout << "Enter scaling point (x y) and positive factor: ";
    if (!(std::cin >> referencePoint.x >> referencePoint.y >> factor)
        || !std::isfinite(referencePoint.x)
        || !std::isfinite(referencePoint.y)
        || !std::isfinite(factor)
        || factor <= 0.0)
    {
      std::cerr << "Error: invalid scaling parameters\n";
      return 1;
    }

    for (int i = 0; i < count; ++i)
    {
      scaleAroundPoint(*shapes[i], referencePoint, factor);
    }

    std::cout << "After scaling:\n";
    printAll(shapes, count);
  }
  catch (const std::exception & error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
