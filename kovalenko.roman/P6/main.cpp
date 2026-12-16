#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/diamond.hpp"
#include "composite-shape.hpp"

#include <cstddef>
#include <cmath>
#include <cctype>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace kovalenko {
  constexpr double half = 0.5;
  constexpr double RECT_WIDTH = 4.0;
  constexpr double RECT_HEIGHT = 2.0;
  constexpr point_t RECT_CENTER{2.0, 1.0};

  constexpr double SQUARE_SIDE = 3.0;
  constexpr point_t SQUARE_CENTER{0.0, 0.0};

  constexpr double DIAMOND_HORIZ = 4.0;
  constexpr double DIAMOND_VERT = 6.0;
  constexpr point_t DIAMOND_CENTER{-2.0, -2.0};

  constexpr double COPY_SCALE = 2.0;
  constexpr std::size_t INVALID_INDEX = 100;

  void printInfo(const Shape& shape, const char* title)
  {
    rectangle_t const rect = shape.getFrameRect();
    std::cout << title << ": area=" << shape.getArea();
    std::cout << " frame=(" << rect.width << ", " << rect.height;
    std::cout << ", " << rect.pos.x << ", " << rect.pos.y << ")\n";
  }

  void printComposite(const CompositeShape& composite, const char* title)
  {
    std::cout << title << " (size=" << composite.size() << ", capacity=" << composite.capacity() << ")\n";
    for (std::size_t i = 0; i < composite.size(); ++i) {
      const Shape& shape = composite.at(i);
      rectangle_t const rect = shape.getFrameRect();
      std::cout << "  " << i << ": area=" << shape.getArea();
      std::cout << " frame=(" << rect.width << ", " << rect.height;
      std::cout << ", " << rect.pos.x << ", " << rect.pos.y << ")\n";
    }
    rectangle_t const total = composite.getFrameRect();
    std::cout << "  TOTAL area=" << composite.getArea();
    std::cout << " frame=(" << total.width << ", " << total.height;
    std::cout << ", " << total.pos.x << ", " << total.pos.y << ")\n\n";
  }

  void scaleComposite(CompositeShape& composite, const point_t& pivot, double k)
  {
    for (std::size_t i = 0; i < composite.size(); ++i) {
      Shape& shape = composite.at(i);
      rectangle_t const rect = shape.getFrameRect();
      point_t const new_center{pivot.x + k * (rect.pos.x - pivot.x), pivot.y + k * (rect.pos.y - pivot.y)};
      shape.scale(k);
      shape.move(new_center);
    }
  }
}

int main()
{
  using namespace kovalenko;

  try {
    std::cout << std::defaultfloat << std::setprecision(10);

    CompositeShape composite;
    std::cout << "empty=" << composite.empty() << " size=" << composite.size() << "\n";

    composite.append(new Rectangle(RECT_WIDTH, RECT_HEIGHT, RECT_CENTER));
    composite.preappend(new Square(SQUARE_SIDE, SQUARE_CENTER));
    composite.add(1, new Diamond(DIAMOND_HORIZ, DIAMOND_VERT, DIAMOND_CENTER));

    printComposite(composite, "Initial composite");

    std::cout << "first area=" << composite.first().getArea() << "\n";
    std::cout << "last area=" << composite.last().getArea() << "\n";
    std::cout << "at(1) area=" << composite.at(1).getArea() << "\n";
    std::cout << "get(2) area=" << composite.get(2).getArea() << "\n\n";

    std::cout << "--- Deep copy demo ---\n";
    CompositeShape copy = composite;
    copy.at(0).scale(COPY_SCALE);
    std::cout << "original first area=" << composite.first().getArea() << "\n";
    std::cout << "copy first area=" << copy.first().getArea() << "\n\n";

    std::cout << "--- Move demo ---\n";
    CompositeShape moved = std::move(copy);
    std::cout << "moved size=" << moved.size() << " copy size=" << copy.size() << "\n\n";

    std::cout << "--- Capacity demo ---\n";
    std::cout << "before reserve: size=" << moved.size() << " capacity=" << moved.capacity() << "\n";
    moved.reserve(10);
    std::cout << "after reserve(10): capacity=" << moved.capacity() << "\n";
    moved.shrink();
    std::cout << "after shrink: capacity=" << moved.capacity() << "\n\n";

    std::cout << "--- at out_of_range demo ---\n";
    try {
      moved.at(INVALID_INDEX);
    } catch (const std::out_of_range& e) {
      std::cout << "caught: " << e.what() << "\n\n";
    }

    std::cout << "--- remove/drop demo ---\n";
    moved.remove(1);
    std::cout << "after remove(1): size=" << moved.size() << "\n";
    moved.dropFirst();
    std::cout << "after dropFirst: size=" << moved.size() << "\n";
    moved.dropLast();
    std::cout << "after dropLast: size=" << moved.size() << "\n\n";

    std::cout << "--- Polymorphic scale via Shape& ---\n";
    const Shape& shape_ref = composite;
    point_t pivot;
    double k = NAN;
    std::cout << "Enter pivot point (x y) and scale factor (k): ";
    if (!(std::cin >> pivot.x >> pivot.y >> k)) {
      std::cerr << "ERROR: Invalid input format. Expected: x y k\n";
      return 1;
    }
    char tail = 0;
    while (std::cin.get(tail) && tail != '\n') {
      if (!std::isspace(static_cast< unsigned char >(tail))) {
        std::cerr << "ERROR: Unexpected characters after input.\n";
        return 1;
      }
    }
    if (k <= 0.0 || !std::isfinite(k) || !std::isfinite(pivot.x) || !std::isfinite(pivot.y)) {
      std::cerr << "ERROR: Scale factor must be positive and finite. Coordinates must be finite.\n";
      return 1;
    }

    printComposite(composite, "Before scale");
    scaleComposite(composite, pivot, k);
    printComposite(composite, "After scale");

    std::cout << "\n--- clear demo ---\n";
    composite.clear();
    std::cout << "after clear: empty=" << composite.empty() << " size=" << composite.size()
              << " capacity=" << composite.capacity() << "\n";
  } catch (const std::exception& e) {
    std::cerr << "ERROR: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
