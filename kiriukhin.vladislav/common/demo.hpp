#ifndef DEMO_HPP
#define DEMO_HPP

#include <cstddef>
#include <bubble.hpp>
#include <circle.hpp>
#include <rectangle.hpp>

namespace kiriukhin {
  struct DemoShapes {
    DemoShapes();

    Rectangle rectangle;
    Circle circle;
    Bubble bubble;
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
