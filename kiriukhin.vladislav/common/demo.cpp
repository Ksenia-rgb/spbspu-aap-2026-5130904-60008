#include <demo.hpp>

#include <cctype>
#include <iostream>
#include <stdexcept>

namespace {
  constexpr kiriukhin::point_t rectPos{2.0, 3.0};
  constexpr double rectWidth = 4.0;
  constexpr double rectHeight = 6.0;
  constexpr kiriukhin::point_t circlePos{-3.0, 1.0};
  constexpr double circleRadius = 2.5;
  constexpr kiriukhin::point_t bubblePos{5.0, -2.0};
  constexpr kiriukhin::point_t bubbleCircle{5.5, -1.5};
  constexpr double bubbleRadius = 3.0;

  void printFrame(const kiriukhin::rectangle_t frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << '\n';
  }
}

namespace kiriukhin {
  DemoShapes::DemoShapes():
    rectangle(rectPos, rectWidth, rectHeight),
    circle(circlePos, circleRadius),
    bubble(bubblePos, bubbleCircle, bubbleRadius)
  {}

  ScaleInput readScale()
  {
    std::cout << "Enter x, y of the scaling point and the scaling factor:\n";
    ScaleInput input{};
    if (!(std::cin >> input.center.x >> input.center.y >> input.factor)) {
      throw std::invalid_argument("invalid input");
    }
    const int next = std::cin.peek();
    if (next != std::char_traits< char >::eof() && !std::isspace(static_cast< unsigned char >(next))) {
      throw std::invalid_argument("invalid input");
    }
    if (input.factor <= 0) {
      throw std::invalid_argument("scale factor must be positive");
    }
    return input;
  }

  void printShape(const Shape & shape, const std::size_t number)
  {
    std::cout << "shape " << number << " area: " << shape.getArea() << '\n';
    std::cout << "shape " << number << " frame: ";
    printFrame(shape.getFrameRect());
  }

  void printTotal(const double area, const rectangle_t frame)
  {
    std::cout << "total area: " << area << '\n';
    std::cout << "total frame: ";
    printFrame(frame);
  }
}
