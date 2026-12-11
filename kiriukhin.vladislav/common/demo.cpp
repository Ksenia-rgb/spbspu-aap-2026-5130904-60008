#include <demo.hpp>

#include <cctype>
#include <iostream>
#include <stdexcept>

namespace {
  void printFrame(const kiriukhin::rectangle_t frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << '\n';
  }
}

namespace kiriukhin {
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
