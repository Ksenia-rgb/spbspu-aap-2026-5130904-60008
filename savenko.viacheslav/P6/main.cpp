#include "composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/bubble.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace savenko {
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 6.0;
  constexpr point_t RECTANGLE_CENTER{1.0, 2.0};

  constexpr double CIRCLE_RADIUS = 3.0;
  constexpr point_t CIRCLE_CENTER{-2.0, 4.0};

  constexpr double BUBBLE_RADIUS = 5.0;
  constexpr point_t BUBBLE_CIRCLE_CENTER{0.0, 0.0};
  constexpr point_t BUBBLE_SHAPE_CENTER{1.0, 1.0};

  void run();
  void scaleShapes(CompositeShape & shapes, point_t center, double k);
  rectangle_t getBoundingRect(const CompositeShape & shapes);
  void printRect(const rectangle_t & rect);
  void printShapesInfo(const CompositeShape & shapes);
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
    CompositeShape shapes;
    shapes.append(Rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_CENTER));
    shapes.preappend(Circle(CIRCLE_RADIUS, CIRCLE_CENTER));
    shapes.add(Bubble(BUBBLE_RADIUS, BUBBLE_CIRCLE_CENTER, BUBBLE_SHAPE_CENTER), 1);

    std::cout << "--- BEFORE SCALING ---\n";
    printShapesInfo(shapes);

    point_t scale_center{0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scale_center.x >> scale_center.y >> k)) {
      throw std::invalid_argument("Invalid input format");
    }

    char tail = '\0';
    while (std::cin.get(tail) && tail != '\n') {
      if (!std::isspace(static_cast< unsigned char >(tail))) {
        throw std::invalid_argument("Unexpected characters after scale factor");
      }
    }

    scaleShapes(shapes, scale_center, k);

    std::cout << "\n--- AFTER SCALING ---\n";
    printShapesInfo(shapes);
  }

  void scaleShapes(CompositeShape & shapes, point_t center, double k)
  {
    if (!std::isfinite(k) || k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y)) {
      throw std::invalid_argument("Scale center coordinates must be finite");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i) {
      Shape & current = shapes.get(i);
      const point_t pos1 = current.getFrameRect().pos;
      current.move(center);
      const point_t pos2 = current.getFrameRect().pos;

      const double dx = pos1.x - pos2.x;
      const double dy = pos1.y - pos2.y;

      current.scale(k);
      current.move(dx * k, dy * k);
    }
  }

  rectangle_t getBoundingRect(const CompositeShape & shapes)
  {
    if (shapes.empty()) {
      throw std::invalid_argument("Cannot frame an empty collection");
    }

    constexpr double TWO = 2.0;

    const rectangle_t first = shapes.first().getFrameRect();
    double min_x = first.pos.x - first.width / TWO;
    double max_x = first.pos.x + first.width / TWO;
    double min_y = first.pos.y - first.height / TWO;
    double max_y = first.pos.y + first.height / TWO;

    for (std::size_t i = 1; i < shapes.size(); ++i) {
      const rectangle_t rect = shapes.get(i).getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width / TWO);
      max_x = std::max(max_x, rect.pos.x + rect.width / TWO);
      min_y = std::min(min_y, rect.pos.y - rect.height / TWO);
      max_y = std::max(max_y, rect.pos.y + rect.height / TWO);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t pos{min_x + width / TWO, min_y + height / TWO};
    return rectangle_t{width, height, pos};
  }

  void printRect(const rectangle_t & rect)
  {
    std::cout << "width = " << rect.width << ", height = " << rect.height << ", center = (" << rect.pos.x << ", "
              << rect.pos.y << ")";
  }

  void printShapesInfo(const CompositeShape & shapes)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const Shape & current = shapes.get(i);
      const double area = current.getArea();
      total_area += area;
      std::cout << "Shape #" << (i + 1) << ": area = " << area << ", frame rect: ";
      printRect(current.getFrameRect());
      std::cout << '\n';
    }
    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Overall bounding rect: ";
    printRect(getBoundingRect(shapes));
    std::cout << '\n';
  }
}
