#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cstdlib>

#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/bubble.hpp"
#include "../common/base-types.hpp"
#include "composite-shape.hpp"

namespace ajdarbekov
{
  const double WIDTH = 8.0;
  const double HEIGHT = 4.0;
  const double RADUISOFCIRCLE = 5.0;
  const double RADUISOFBUBBLE = 7.0;
  const point_t POINT1 = {2.0, 0.0};
  const point_t POINT2 = {5.0, -4.0};
  const point_t POINT3 = {-3.0, 1.0};

  const double TWO = 2.0;
  const char* const INVALID_ARGUMENT = "Invalid argument";
  const char* const EMPTY_SHAPES = "CompositeShape is empty";

  void run();
  void shapesInfo(const CompositeShape& shapes);
  void frameAll(const CompositeShape& shapes);
  void scaleShapes(CompositeShape& shapes, point_t point, double k);
  void scaleShape(Shape& shape, point_t point, double k);
}

int main()
{
  try
  {
    ajdarbekov::run();
  }
  catch (const std::exception& ex)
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
    const Rectangle RECTANGLE(WIDTH, HEIGHT, POINT1);
    const Circle CIRCLE(RADUISOFCIRCLE, POINT2);
    const Bubble BUBBLE(RADUISOFBUBBLE, POINT3);

    CompositeShape shapes;
    shapes.append(RECTANGLE);
    shapes.preappend(CIRCLE);
    shapes.add(1, BUBBLE);

    std::cout << "before scaling:\n";
    shapesInfo(shapes);

    point_t scale_point = {0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scale_point.x >> scale_point.y >> k))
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

    scaleShapes(shapes, scale_point, k);

    std::cout << "after scaling:\n";
    shapesInfo(shapes);
  }

  void shapesInfo(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::logic_error(EMPTY_SHAPES);
    }

    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& current = shapes.at(i);
      const double AREA = current.getArea();
      const rectangle_t FRAME = current.getFrameRect();
      total_area += AREA;

      std::cout << "shape № " << (i + 1) << "\n";
      std::cout << "area = " << AREA << "\n";
      std::cout << "frame width = " << FRAME.width << "\n";
      std::cout << "frame height = " << FRAME.height << "\n";
      std::cout << "frame center = " << FRAME.pos.x << ", " << FRAME.pos.y << "\n";
    }
    std::cout << "Total area = " << total_area << "\n";

    frameAll(shapes);
  }

  void frameAll(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::logic_error(EMPTY_SHAPES);
    }

    const rectangle_t FIRST = shapes.first().getFrameRect();
    double min_x = FIRST.pos.x - FIRST.width / TWO;
    double min_y = FIRST.pos.y - FIRST.height / TWO;
    double max_x = FIRST.pos.x + FIRST.width / TWO;
    double max_y = FIRST.pos.y + FIRST.height / TWO;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t CURRENT = shapes.at(i).getFrameRect();
      min_x = std::min(min_x, CURRENT.pos.x - CURRENT.width / TWO);
      min_y = std::min(min_y, CURRENT.pos.y - CURRENT.height / TWO);
      max_x = std::max(max_x, CURRENT.pos.x + CURRENT.width / TWO);
      max_y = std::max(max_y, CURRENT.pos.y + CURRENT.height / TWO);
    }

    std::cout << "global frame width = " << max_x - min_x << "\n";
    std::cout << "global frame height = " << max_y - min_y << "\n";
    std::cout << "global frame center = " << (max_x + min_x) / TWO << ", " << (max_y + min_y) / TWO << "\n\n";
  }

  void scaleShapes(CompositeShape& shapes, point_t point, double k)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleShape(shapes.get(i), point, k);
    }
  }

  void scaleShape(Shape& shape, point_t point, double k)
  {
    const point_t FRAME_BEFORE = shape.getFrameRect().pos;
    shape.move(point);
    const point_t FRAME_AFTER = shape.getFrameRect().pos;

    const double DX = FRAME_BEFORE.x - FRAME_AFTER.x;
    const double DY = FRAME_BEFORE.y - FRAME_AFTER.y;

    shape.scale(k);
    shape.move(DX * k, DY * k);
  }
}
