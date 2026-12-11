#ifndef DEMO_HPP
#define DEMO_HPP

#include <cstddef>
#include <bubble.hpp>
#include <circle.hpp>
#include <rectangle.hpp>

namespace kiriukhin {
  struct DemoShapes {
    Rectangle rectangle{{2.0, 3.0}, 4.0, 6.0};
    Circle circle{{-3.0, 1.0}, 2.5};
    Bubble bubble{{5.0, -2.0}, {5.5, -1.5}, 3.0};
  };

  struct ScaleInput {
    point_t center;
    double factor;
  };

  ScaleInput readScale();
  void printShape(const Shape & shape, std::size_t number);
  void printTotal(double area, rectangle_t frame);
}

#endif
