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

    std::cout << "Enter scale center coordinates (X and Y) and scale coefficient: ";
    point_t scale_point = {0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scale_point.x >> scale_point.y >> k))
    {
      throw std::invalid_argument("Invalid input format.");
    }

    int nextChar = std::cin.peek();
    while (nextChar != EOF && nextChar != '\n')
    {
      if (!std::isspace(nextChar))
      {
        throw std::invalid_argument("Invalid scale parameter token.");
      }
      std::cin.get();
      nextChar = std::cin.peek();
    }

    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be strictly greater than zero .");
    }

    // Изотропное масштабирование всей структуры относительно заданной точки
    const rectangle_t oldFrame = container.getFrameRect();
    const double dx = scale_point.x + k * (oldFrame.pos.x - scale_point.x) - oldFrame.pos.x;
    const double dy = scale_point.y + k * (oldFrame.pos.y - scale_point.y) - oldFrame.pos.y;

    container.move(dx, dy);
    container.scale(k);

    std::cout << "After Scaling:\n";
    printCompositeInfo(container);
  }

  void printCompositeInfo(const CompositeShape &container)
  {
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < container.size(); ++i)
    {
      const Shape *shape = container.get(i);
      const rectangle_t frame = shape->getFrameRect();
      std::cout << "Shape " << i + 1 << " - Area: " << shape->getArea();
      std::cout << " | Frame: W=" << frame.width << ", H=" << frame.height;
      std::cout << ", Center=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    const rectangle_t commonFrame = container.getFrameRect();
    std::cout << "Total Area: " << container.getArea() << "\n";
    std::cout << "Common Frame - W=" << commonFrame.width;
    std::cout << ", H=" << commonFrame.height;
    std::cout << ", Center=(" << commonFrame.pos.x << ", " << commonFrame.pos.y << ")\n\n";
  }
}
