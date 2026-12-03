#include "rectangle.hpp"
#include "circle.hpp"
#include "bubble.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace savenko {
  constexpr std::size_t SHAPES_COUNT = 3;

  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 6.0;
  constexpr point_t RECTANGLE_CENTER{1.0, 2.0};

  constexpr double CIRCLE_RADIUS = 3.0;
  constexpr point_t CIRCLE_CENTER{-2.0, 4.0};

  constexpr double BUBBLE_RADIUS = 5.0;
  constexpr point_t BUBBLE_CIRCLE_CENTER{0.0, 0.0};
  constexpr point_t BUBBLE_SHAPE_CENTER{1.0, 1.0};

  void run();
  void scaleShapes(Shape * const * shapes, std::size_t count, point_t center, double k);
  rectangle_t getBoundingRect(const Shape * const * shapes, std::size_t count);
  void printRect(const rectangle_t & rect);
  void printShapesInfo(const Shape * const * shapes, std::size_t count);
}

int main()
{
  std::cout << std::fixed << std::setprecision(2);

  try {
    savenko::run();
  } catch (const std::exception & e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}

namespace savenko {
  void run()
  {
    Rectangle rect(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_CENTER);
    Circle circle(CIRCLE_RADIUS, CIRCLE_CENTER);
    Bubble bubble(BUBBLE_RADIUS, BUBBLE_CIRCLE_CENTER, BUBBLE_SHAPE_CENTER);

    Shape * shapes[SHAPES_COUNT] = {&rect, &circle, &bubble};

    std::cout << "--- BEFORE SCALING ---\n";
    printShapesInfo(shapes, SHAPES_COUNT);

    point_t scaleCenter{0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scaleCenter.x >> scaleCenter.y >> k)) {
      throw std::invalid_argument("Invalid input format");
    }

    char tail = '\0';
    while (std::cin.get(tail) && tail != '\n') {
      if (!std::isspace(static_cast< unsigned char >(tail))) {
        throw std::invalid_argument("Unexpected characters after scale factor");
      }
    }

    scaleShapes(shapes, SHAPES_COUNT, scaleCenter, k);

    std::cout << "\n--- AFTER SCALING ---\n";
    printShapesInfo(shapes, SHAPES_COUNT);
  }

  void scaleShapes(Shape * const * shapes, std::size_t count, point_t center, double k)
  {
    if (!std::isfinite(k) || k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y)) {
      throw std::invalid_argument("Scale center coordinates must be finite");
    }

    for (std::size_t i = 0; i < count; ++i) {
      const point_t pos1 = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      const point_t pos2 = shapes[i]->getFrameRect().pos;

      const double dx = pos1.x - pos2.x;
      const double dy = pos1.y - pos2.y;

      shapes[i]->scale(k);
      shapes[i]->move(dx * k, dy * k);
    }
  }

  rectangle_t getBoundingRect(const Shape * const * shapes, std::size_t count)
  {
    if (count == 0) {
      throw std::invalid_argument("Cannot frame an empty collection");
    }

    const rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < count; ++i) {
      const rectangle_t rect = shapes[i]->getFrameRect();
      minX = std::min(minX, rect.pos.x - rect.width / 2.0);
      maxX = std::max(maxX, rect.pos.x + rect.width / 2.0);
      minY = std::min(minY, rect.pos.y - rect.height / 2.0);
      maxY = std::max(maxY, rect.pos.y + rect.height / 2.0);
    }

    const double width = maxX - minX;
    const double height = maxY - minY;
    const point_t pos{minX + width / 2.0, minY + height / 2.0};
    return rectangle_t{width, height, pos};
  }

  void printRect(const rectangle_t & rect)
  {
    std::cout << "width = " << rect.width << ", height = " << rect.height << ", center = (" << rect.pos.x << ", "
              << rect.pos.y << ")";
  }

  void printShapesInfo(const Shape * const * shapes, std::size_t count)
  {
    double totalArea = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      totalArea += area;
      std::cout << "Shape #" << (i + 1) << ": area = " << area << ", frame rect: ";
      printRect(shapes[i]->getFrameRect());
      std::cout << '\n';
    }
    std::cout << "Total area: " << totalArea << '\n';
    std::cout << "Overall bounding rect: ";
    printRect(getBoundingRect(shapes, count));
    std::cout << '\n';
  }
}
