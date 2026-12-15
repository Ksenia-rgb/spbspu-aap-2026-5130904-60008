#include "shape.hpp"
#include <iostream>

namespace koshutin
{
  void printFrame(const Shape &shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << "\n";
  }
}

