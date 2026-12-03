#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "circle.hpp"
#include "bubble.hpp"

namespace stremetskiy
{
  const double WIDTH = 3.0;
  const double HEIGHT = 2.0;
  const double R_CIRCLE = 4.0;
  const double R_BUBBLE = 6.0;

  const point_t POINT1 = {0.0, 0.0};
  const point_t POINT2 = {5.0, 5.0};
  const point_t POINT3 = {-4.0, -4.0};
  const point_t POINT4 = {-2.0, -2.0};
  const rectangle_t ZERORECT = {0.0, 0.0, {0.0, 0.0}};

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

    try
    {
      shapes[0] = new Rectangle(WIDTH, HEIGHT, POINT1);
      shapes[1] = new Circle(R_CIRCLE, POINT2);
      shapes[2] = new Bubble(R_BUBBLE, POINT3, POINT4);
    }
    catch (const std::exception &e)
    {
      std::cerr << "Initialization error: " << e.what() << "\n";
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
        delete shapes[i];
      throw;
    }

    printShapesInfo(shapes, SHAPES_COUNT);

    point_t scalePoint;
    double k = 0.0;

    if (!(std::cin >> scalePoint.x >> scalePoint.y >> k))
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
        delete shapes[i];
      throw std::invalid_argument("Invalid input format.");
    }

    if (k <= ZERO)
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
        delete shapes[i];
      throw std::invalid_argument("Scale coefficient must be strictly greater than zero.");
    }

    try
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
      {
        scaleShape(shapes[i], scalePoint, k);
      }
    }
    catch (const std::exception &e)
    {
      for (size_t i = 0; i < SHAPES_COUNT; ++i)
        delete shapes[i];
      throw;
    }

    std::cout << "=== After Scaling ===\n";
    printShapesInfo(shapes, SHAPES_COUNT);

    for (size_t i = 0; i < SHAPES_COUNT; ++i)
    {
      delete shapes[i];
    }
  }

  void scaleShape(Shape* shape, const stremetskiy::point_t& scaleP, double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }
  rectangle_t frame = shape->getFrameRect();
  point_t initialCenter = frame.pos;

  double newX = scaleP.x + k * (initialCenter.x - scaleP.x);
  double newY = scaleP.y + k * (initialCenter.y - scaleP.y);
  shape->move({newX, newY});

  shape->scale(k);
}

  rectangle_t getCommonFrameRect(Shape *const shapes[], size_t count)
  {
    if (count == 0)
    {
      return ZERORECT;
    }

    rectangle_t firstFrame = shapes[0]->getFrameRect();
    double minX = firstFrame.pos.x - firstFrame.width / TWO;
    double maxX = firstFrame.pos.x + firstFrame.width / TWO;
    double minY = firstFrame.pos.y - firstFrame.height / TWO;
    double maxY = firstFrame.pos.y + firstFrame.height / TWO;

    for (size_t i = 1; i < count; ++i)
    {
      rectangle_t frame = shapes[i]->getFrameRect();
      minX = std::min(minX, frame.pos.x - frame.width / TWO);
      maxX = std::max(maxX, frame.pos.x + frame.width / TWO);
      minY = std::min(minY, frame.pos.y - frame.height / TWO);
      maxY = std::max(maxY, frame.pos.y + frame.height / TWO);
    }

    double commonWidth = maxX - minX;
    double commonHeight = maxY - minY;
    point_t commonCenter = {minX + commonWidth / TWO, minY + commonHeight / TWO};

    return {commonWidth, commonHeight, commonCenter};
  }

  void printShapesInfo(Shape *const shapes[], size_t count)
  {
    double totalArea = ZERO;
    std::cout << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < count; ++i)
    {
      double area = shapes[i]->getArea();
      totalArea += area;
      rectangle_t frame = shapes[i]->getFrameRect();

      std::cout << "Shape " << i + 1 << " - Area: " << area
                << " | Frame: W=" << frame.width << ", H=" << frame.height
                << ", Center=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    std::cout << "Total Area: " << totalArea << "\n";
    rectangle_t commonFrame = getCommonFrameRect(shapes, count);
    std::cout << "Common Frame - W=" << commonFrame.width << ", H=" << commonFrame.height
              << ", Center=(" << commonFrame.pos.x << ", " << commonFrame.pos.y << ")\n\n";
  }
}