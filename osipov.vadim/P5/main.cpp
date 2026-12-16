#include <iostream>
#include <limits>
#include "xquare.hpp"
#include "rectangle.hpp"

void printShapes(shapes::Shape * shapes[], int count)
{
  for (int i = 0; i < count; ++i)
  {
    shapes::rectangle_t frame = shapes[i]->getFrameRect();
    std::cout << "Shape " << (i + 1) << ":\n";
    std::cout << "  Area: " << shapes[i]->getArea() << "\n";
    std::cout << "  Frame: width=" << frame.width
              << ", height=" << frame.height
              << ", center=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }
}

void printOverallInfo(shapes::Shape * shapes[], int count)
{
  double totalArea = 0.0;
  double minX = std::numeric_limits<double>::max();
  double maxX = std::numeric_limits<double>::lowest();
  double minY = std::numeric_limits<double>::max();
  double maxY = std::numeric_limits<double>::lowest();

  for (int i = 0; i < count; ++i)
  {
    totalArea += shapes[i]->getArea();
    shapes::rectangle_t frame = shapes[i]->getFrameRect();

    double left = frame.pos.x - (frame.width / 2.0);
    double right = frame.pos.x + (frame.width / 2.0);
    double bottom = frame.pos.y - (frame.height / 2.0);
    double top = frame.pos.y + (frame.height / 2.0);

   if (left < minX)
    {
      minX = left;
    }
    if (right > maxX)
    {
      maxX = right;
    }
    if (bottom < minY)
    {
      minY = bottom;
    }
    if (top > maxY)
    {
      maxY = top;
    }
  }
  std::cout << "Overall total area: " << totalArea << "\n";
  std::cout << "Overall frame: width=" << (maxX - minX)
            << ", height=" << (maxY - minY)
            << ", center=(" << ((maxX + minX) / 2.0)
            << ", " << ((maxY + minY) / 2.0) << ")\n\n";
}

void scaleShapes(shapes::Shape * shapes[], int count, const shapes::point_t & center, double coefficient)
{
  for (int i = 0; i < count; ++i)
  {
    shapes::point_t pos = shapes[i]->getFrameRect().pos;
    double newX = center.x + ((pos.x - center.x) * coefficient);
    double newY = center.y + ((pos.y - center.y) * coefficient);
    shapes::point_t newPos = {newX, newY};

    shapes[i]->move(newPos);
    shapes[i]->scale(coefficient);
  }
}

void cleanup(shapes::Shape * shapes[], int count)
{
  for (int i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
}

int main()
{
  const int shapeCount = 3;
  shapes::Shape * shapes[shapeCount];

  try
  {
    shapes[0] = new shapes::Xquare(10.0, {0.0, 0.0});
    shapes[1] = new shapes::Xquare(4.0, {5.0, 5.0});
    shapes[2] = new shapes::Rectangle(8.0, 6.0, {2.0, 2.0});
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error creating shapes: " << e.what() << "\n";
    return 1;
  }

  std::cout << "--- Before scaling ---\n";
  printShapes(shapes, shapeCount);
  printOverallInfo(shapes, shapeCount);

  shapes::point_t center = {0.0, 0.0};
  double coefficient = 0.0;

  std::cout << "Enter scaling center (x y): ";
  if (!(std::cin >> center.x >> center.y))
  {
    std::cerr << "Invalid center input\n";
    cleanup(shapes, shapeCount);
    return 1;
  }

  std::cout << "Enter scaling coefficient: ";
  if (!(std::cin >> coefficient) || coefficient <= 0.0)
  {
    std::cerr << "Invalid coefficient\n";
    cleanup(shapes, shapeCount);
    return 1;
  }

  scaleShapes(shapes, shapeCount, center, coefficient);

  std::cout << "\n--- After scaling ---\n";
  printShapes(shapes, shapeCount);
  printOverallInfo(shapes, shapeCount);

  cleanup(shapes, shapeCount);
  return 0;
}
