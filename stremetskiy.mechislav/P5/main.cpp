#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <cctype>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/bubble.hpp"

namespace stremetskiy
{
  const double WIDTH = 3.0;
  const double HEIGHT = 2.0;
  const double RADIUSOFCIRCLE = 4.0;
  const double RADIUSOFBUBBLE = 6.0;

  const point_t POINT1 = {0.0, 0.0};
  const point_t POINT2 = {5.0, 5.0};
  const point_t POINT3 = {-4.0, -4.0};
  const point_t POINT4 = {-2.0, -2.0};
  const rectangle_t ZERORECTANGLE = {0.0, 0.0, {0.0, 0.0}};

  const double ZERO = 0.0;
  const double TWO = 2.0;

  void scaleShape(Shape *, const point_t &, double);
  rectangle_t getCommonFrameRect(Shape *const[], size_t);
  void printShapesInfo(Shape *const[], size_t);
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
    const size_t SHAPES_COUNT = 3;
    Shape *shapes[SHAPES_COUNT] = {nullptr, nullptr, nullptr};

    shapes[0] = new Rectangle(WIDTH, HEIGHT, POINT1);
    shapes[1] = new Circle(RADIUSOFCIRCLE, POINT2);
    shapes[2] = new Bubble(RADIUSOFBUBBLE, POINT3, POINT4);

    std::cout << "Before scaling:\n";
    printShapesInfo(shapes, SHAPES_COUNT);

    point_t scale_point = {0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scale_point.x >> scale_point.y >> k))
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
      {
        delete shapes[i];
      }
      throw std::invalid_argument("Invalid input format.");
    }

    int next_char = std::cin.peek();
    while (next_char != EOF && next_char != '\n')
    {
      if (!std::isspace(next_char))
      {
        for (size_t i = 0; i < SHAPES_COUNT; ++i)
        {
          delete shapes[i];
        }
        throw std::invalid_argument("Invalid scale parameter token.");
      }
      std::cin.get();
      next_char = std::cin.peek();
    }

    if (k <= ZERO)
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
      {
        delete shapes[i];
      }
      throw std::invalid_argument("Scale coefficient must be strictly greater than zero.");
    }

    try
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
      {
        scaleShape(shapes[i], scale_point, k);
      }
    }
    catch (const std::exception &e)
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
      {
        delete shapes[i];
      }
      throw;
    }

    std::cout << "After Scaling:\n";
    printShapesInfo(shapes, SHAPES_COUNT);

    for (size_t i = 0; i < SHAPES_COUNT; ++i)
    {
      delete shapes[i];
    }
  }

  void scaleShape(Shape *shape, const point_t &scale_p, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }
    const rectangle_t frame = shape->getFrameRect();
    const point_t initial_center = frame.pos;

    const double dx = initial_center.x - scale_p.x;
    const double dy = initial_center.y - scale_p.y;

    shape->move(dx * (k - 1.0), dy * (k - 1.0));
    shape->scale(k);
  }

  rectangle_t getCommonFrameRect(Shape *const shapes[], size_t count)
  {
    if (count == 0)
    {
      return ZERORECTANGLE;
    }

    const rectangle_t first_frame = shapes[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / TWO;
    double max_x = first_frame.pos.x + first_frame.width / TWO;
    double min_y = first_frame.pos.y - first_frame.height / TWO;
    double max_y = first_frame.pos.y + first_frame.height / TWO;

    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / TWO);
      max_x = std::max(max_x, frame.pos.x + frame.width / TWO);
      min_y = std::min(min_y, frame.pos.y - frame.height / TWO);
      max_y = std::max(max_y, frame.pos.y + frame.height / TWO);
    }

    const double com_width = max_x - min_x;
    const double com_height = max_y - min_y;
    const point_t com_center = {min_x + com_width / TWO, min_y + com_height / TWO};

    return {com_width, com_height, com_center};
  }

  void printShapesInfo(Shape *const shapes[], size_t count)
  {
    double total_area = ZERO;
    std::cout << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      const rectangle_t frame = shapes[i]->getFrameRect();

      std::cout << "Shape " << i + 1 << " - Area: " << area;
      std::cout << " | Frame: W=" << frame.width << ", H=" << frame.height;
      std::cout << ", Center=(" << frame.pos.x << ", ";
      std::cout << frame.pos.y << ")\n";
    }

    std::cout << "Total Area: " << total_area << "\n";
    const rectangle_t common_frame = getCommonFrameRect(shapes, count);
    std::cout << "Common Frame - W=" << common_frame.width;
    std::cout << ", H=" << common_frame.height;
    std::cout << ", Center=(" << common_frame.pos.x << ", ";
    std::cout << common_frame.pos.y << ")\n\n";
  }
}
