#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <exception>
#include <iostream>

#include "base-types.hpp"
#include "bubble.hpp"
#include "circle.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace kiriukhin {
  void scaleAbout(Shape *const *const shapes, const std::size_t count, const point_t center, const double k)
  {
    for (std::size_t i = 0; i < count; ++i) {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      const point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(k);
      shapes[i]->move(k * (before.x - after.x), k * (before.y - after.y));
    }
  }

  rectangle_t getTotalFrame(const Shape *const *const shapes, const std::size_t count)
  {
    const double half = 0.5;
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    for (std::size_t i = 1; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
    }
    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {left + width * half, bottom + height * half}};
  }

  void printFrame(const rectangle_t frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << '\n';
  }

  void printInfo(const Shape *const *const shapes, const std::size_t count)
  {
    double total = 0;
    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      total += area;
      std::cout << "shape " << i + 1 << " area: " << area << '\n';
      std::cout << "shape " << i + 1 << " frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "total area: " << total << '\n';
    std::cout << "total frame: ";
    printFrame(getTotalFrame(shapes, count));
  }
}

int main()
{
  try {
    const kiriukhin::point_t rectPos = {2.0, 3.0};
    const double rectWidth = 4.0;
    const double rectHeight = 6.0;
    const kiriukhin::point_t circlePos = {-3.0, 1.0};
    const double circleRadius = 2.5;
    const kiriukhin::point_t bubblePos = {5.0, -2.0};
    const kiriukhin::point_t bubbleCircle = {5.5, -1.5};
    const double bubbleRadius = 3.0;

    kiriukhin::Rectangle rectangle(rectPos, rectWidth, rectHeight);
    kiriukhin::Circle circle(circlePos, circleRadius);
    kiriukhin::Bubble bubble(bubblePos, bubbleCircle, bubbleRadius);
    kiriukhin::Shape *const shapes[] = {&rectangle, &circle, &bubble};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    kiriukhin::printInfo(shapes, count);

    std::cout << "Enter x, y of the scaling point and the scaling factor:\n";
    kiriukhin::point_t center = {0, 0};
    double k = 0;
    if (!(std::cin >> center.x >> center.y >> k)) {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    const int next = std::cin.peek();
    if (next != EOF && !std::isspace(static_cast< unsigned char >(next))) {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    if (k <= 0) {
      std::cerr << "Error: scale factor must be positive\n";
      return 1;
    }

    kiriukhin::scaleAbout(shapes, count, center, k);
    kiriukhin::printInfo(shapes, count);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
