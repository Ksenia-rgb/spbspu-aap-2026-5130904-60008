#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <iomanip>

#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/bubble.hpp"

namespace ajdarbekov
{
  const double TWO = 2.0;
  const double WIDTH = 8.0;
  const double HEIGHT = 4.0;
  const double RADUISOFCIRCLE = 5.0;
  const double RADUISOFBUBBLE = 7.0;
  const point_t POINT1 = {2.0, 0.0};
  const point_t POINT2 = {5.0, -4.0};
  const point_t POINT3 = {-3.0, 1.0};
  const size_t QUANTITY = 3;
  const char* const INVALID_ARGUMENT = "Invalid argument";

  void run();
  void shapesInfo(const Shape* const*, size_t);
  void frameAll(const Shape* const*, size_t);
  void scaleShapes(Shape* const*, size_t, point_t, double);
}

int main()
{
  try
  {
    ajdarbekov::run();
  }
  catch (const std::invalid_argument& ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }
  return 0;
}

namespace ajdarbekov
{
  void run()
  {
    Rectangle rectangle(WIDTH, HEIGHT, POINT1);
    Circle circle(RADUISOFCIRCLE, POINT2);
    Bubble bubble(RADUISOFBUBBLE, POINT3);

    Shape* const SHAPES[QUANTITY] = {&rectangle, &circle, &bubble};

    std::cout << "before scaling: " << "\n";

    shapesInfo(SHAPES, QUANTITY);

    point_t scale_point = {0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scale_point.x >> scale_point.y >> k) || !std::isfinite(scale_point.x)
        || !std::isfinite(scale_point.y) || !std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(INVALID_ARGUMENT);
    }

    while (std::cin.peek() == ' ' || std::cin.peek() == '\t')
    {
      std::cin.get();
    }

    const int NEXT_CHAR = std::cin.peek();
    if ((NEXT_CHAR != '\n' && NEXT_CHAR != std::char_traits< char >::eof()) || !std::isfinite(scale_point.x)
        || !std::isfinite(scale_point.y) || !std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(INVALID_ARGUMENT);
    }

    scaleShapes(SHAPES, QUANTITY, scale_point, k);

    std::cout << "after scaling: " << "\n";

    shapesInfo(SHAPES, QUANTITY);
  }

  void shapesInfo(const Shape* const* shapes, size_t quantity)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < quantity; ++i)
    {
      const double AREA = shapes[i]->getArea();
      const rectangle_t FRAME = shapes[i]->getFrameRect();
      total_area += AREA;
      std::cout << "shape № " << (i + 1) << "\n";
      std::cout << std::fixed << std::setprecision(TWO) << "area = " << AREA << "\n";
      std::cout << "frame width = " << FRAME.width << "\n";
      std::cout << "frame height = " << FRAME.height << "\n";
      std::cout << "frame center = " << FRAME.pos.x << ", " << FRAME.pos.y << "\n" << "\n";
    }
    std::cout << std::fixed << std::setprecision(TWO) << "Total area = " << total_area << "\n" << "\n";

    frameAll(shapes, quantity);
  }

  void frameAll(const Shape* const* shapes, size_t quantity)
  {
    const rectangle_t FIRST = shapes[0]->getFrameRect();
    double min_x = FIRST.pos.x - FIRST.width / TWO;
    double min_y = FIRST.pos.y - FIRST.height / TWO;
    double max_x = FIRST.pos.x + FIRST.width / TWO;
    double max_y = FIRST.pos.y + FIRST.height / TWO;

    for (size_t i = 1; i < quantity; ++i)
    {
      const rectangle_t CURRENT = shapes[i]->getFrameRect();
      min_x = std::min(min_x, CURRENT.pos.x - CURRENT.width / TWO);
      min_y = std::min(min_y, CURRENT.pos.y - CURRENT.height / TWO);
      max_x = std::max(max_x, CURRENT.pos.x + CURRENT.width / TWO);
      max_y = std::max(max_y, CURRENT.pos.y + CURRENT.height / TWO);
    }
    std::cout << "global frame width = " << max_x - min_x << "\n";
    std::cout << "global frame height = " << max_y - min_y << "\n";
    std::cout << "global frame center = " << (max_x + min_x) / TWO << ", " << (max_y + min_y) / TWO << "\n" << "\n";
  }

  void scaleShapes(Shape* const* shapes, size_t quantity, point_t point, double k)
  {
    for (size_t i = 0; i < quantity; ++i)
    {
      const point_t FRAME_BEFORE = shapes[i]->getFrameRect().pos;
      shapes[i]->move(point);
      const point_t FRAME_AFTER = shapes[i]->getFrameRect().pos;

      const double DX = FRAME_BEFORE.x - FRAME_AFTER.x;
      const double DY = FRAME_BEFORE.y - FRAME_AFTER.y;

      shapes[i]->scale(k);
      shapes[i]->move(DX * k, DY * k);
    }
  }
}
