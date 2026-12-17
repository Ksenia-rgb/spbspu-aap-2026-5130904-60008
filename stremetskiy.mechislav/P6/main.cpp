#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cctype>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/bubble.hpp"
#include "composite-shape.hpp"

namespace stremetskiy
{
  const double WIDTH = 4.0;
  const double HEIGHT = 6.0;
  const double RADIUSOFCIRCLE = 3.0;
  const double RADIUSOFBUBBLE = 2.0;

  const point_t POINT1 = {0.0, 0.0};
  const point_t POINT2 = {5.0, 5.0};
  const point_t POINT3 = {-2.0, -2.0};
  const point_t POINT4 = {-2.5, -2.5};

  void scaleCompShape(CompositeShape &, const point_t &, double);
  void printCompositeInfo(const CompositeShape &container);
  void run();
}

int main()
{
  try
  {
    stremetskiy::run();
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}

namespace stremetskiy
{
  void scaleCompShape(CompositeShape &cont, const point_t &scale_p, double k)
  {
    const rectangle_t old_f = cont.getFrameRect();
    const double dx = scale_p.x + k * (old_f.pos.x - scale_p.x) - old_f.pos.x;
    const double dy = scale_p.y + k * (old_f.pos.y - scale_p.y) - old_f.pos.y;

    cont.move(dx, dy);
    cont.scale(k);
  }

  void run()
  {
    CompositeShape container;

    Rectangle rect(WIDTH, HEIGHT, POINT1);
    Circle circle(RADIUSOFCIRCLE, POINT2);
    Bubble bubble(RADIUSOFBUBBLE, POINT3, POINT4);

    container.append(&rect);
    container.append(&circle);
    container.append(&bubble);

    std::cout << "Before scaling:\n";
    printCompositeInfo(container);

    std::cout << "Enter scale center coordinates (X and Y) and scale coefficient:";
    point_t scale_point = {0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scale_point.x >> scale_point.y >> k))
    {
      throw std::invalid_argument("Invalid input format.");
    }

    int next_char = std::cin.peek();
    while (next_char != EOF && next_char != '\n')
    {
      if (!std::isspace(next_char))
      {
        throw std::invalid_argument("Invalid scale parameter token.");
      }
      std::cin.get();
      next_char = std::cin.peek();
    }

    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be strictly greater than zero.");
    }

    scaleCompShape(container, scale_point, k);

    std::cout << "After Scaling:\n";
    printCompositeInfo(container);
  }

  void printCompositeInfo(const CompositeShape &container)
  {
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < container.size(); ++i)
    {
      const Shape &shape = container.get(i);
      const rectangle_t frame = shape.getFrameRect();
      std::cout << "Shape " << i + 1 << " - Area: " << shape.getArea();
      std::cout << " | Frame: W=" << frame.width << ", H=" << frame.height;
      std::cout << ", Center=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    const rectangle_t common_frame = container.getFrameRect();
    std::cout << "Total Area: " << container.getArea() << "\n";
    std::cout << "Common Frame - W=" << common_frame.width;
    std::cout << ", H=" << common_frame.height;
    std::cout << ", Center=(" << common_frame.pos.x << ", " << common_frame.pos.y << ")\n\n";
  }
}
