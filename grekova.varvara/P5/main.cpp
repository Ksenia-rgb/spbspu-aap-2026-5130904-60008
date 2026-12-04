#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "rectangle.hpp"
#include "shape.hpp"
#include "xquare.hpp"
#include "constants.hpp"

namespace grekova
{
  const std::string ERROR_INPUT = "Invalid input";
  const std::string ERROR_AMOUNT = "Empty input";

  const double rectangle_width = 4.0;
  const double rectangle_height = 2.0;
  const double xquare_side = 3.2;
  const point_t rectangle_center = {2.0, 1.0};
  const point_t xquare_center = {3.0, 8.0};

  void printShapes(Shape* const shapes[], int count);
  void printFrame(const rectangle_t& frame);
  void scaleShapes(Shape **shapes, int count, point_t point, double factor);
  grekova::rectangle_t getTotalFrame(Shape* const* shapes, int count);
}

int main()
{
  try
  {
    grekova::Rectangle rectangle(
      grekova::rectangle_center,
      grekova::rectangle_width,
      grekova::rectangle_height);

    grekova::Xquare xquare(
      grekova::xquare_center,
      grekova::xquare_side);

    grekova::Shape *shapes[] = {&rectangle, &xquare};

    int count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    grekova::printShapes(shapes, count);

    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;

    std::cout << "\nEnter scaling point coordinates and factor:\n";

    if (!(std::cin >> x >> y >> factor) || !std::isfinite(x) 
        || !std::isfinite(y) || !std::isfinite(factor)
        || factor <= 0.0 || !((std::cin >> std::ws).eof()))
    {
      throw std::invalid_argument(grekova::ERROR_INPUT);
    }

    grekova::scaleShapes(shapes, count, {x, y}, factor);

    std::cout << "After scaling:\n";
    grekova::printShapes(shapes, count);
  }
  catch(const std::invalid_argument &exception)
  {
    std::cerr << exception.what() << "\n";
    return EXIT_FAILURE;
  }
}

namespace grekova
{
  void printShapes(Shape* const shapes[], int count)
  {
    double total_area = 0.0;

    for (size_t i = 0; i < count; ++i)
    {
      std::cout << "\tarea = " << shapes[i]->getArea() << "\n";
      total_area += shapes[i]->getArea();
      std::cout << "\tframe: ";
      const rectangle_t frame = shapes[i]->getFrameRect();
      printFrame(frame);
      std::cout << "\n";
    }

    std::cout << "\tTotal area = " << total_area << "\n";

    printFrame(getTotalFrame(shapes, count));
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", center coordinates = ( " << frame.center.x;
    std::cout << ", " << frame.center.y << " )\n";
  }

  grekova::rectangle_t getTotalFrame(Shape* const* shapes, int count)
  {
    if (count == 0)
    {
      throw std::invalid_argument(ERROR_AMOUNT);
    }

    rectangle_t frame = shapes[0]->getFrameRect();
    double min_x = frame.center.x - frame.width / TWO;
    double max_x = frame.center.x + frame.width / TWO;
    double min_y = frame.center.y - frame.height / TWO;
    double max_y = frame.center.y + frame.height / TWO;

    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();

      const double frame_min_x = frame.center.x - frame.width / TWO;
      const double frame_max_x = frame.center.x + frame.width / TWO;
      const double frame_min_y = frame.center.y - frame.height / TWO;
      const double frame_max_y = frame.center.y + frame.height / TWO;

      min_x = (min_x < frame_min_x ? min_x : frame_min_x);
      max_x = (max_x > frame_max_x ? max_x : frame_max_x);
      min_y = (min_y < frame_min_y ? min_y : frame_min_y);
      max_y = (max_y > frame_max_y ? max_y : frame_max_y);
    }

    return rectangle_t{max_x - min_x, max_y - min_y, {(min_x + max_x) / TWO, (min_y + max_y) / TWO}};
  }

  void scaleShapes(Shape **shapes, int count, point_t point, double factor)
  {
    for (size_t i = 0; i < count; ++i)
    {
      shapes[i]->scale(factor);

      const double new_x = point.x + factor * (shapes[i]->getFrameRect().center.x - point.x);
      const double new_y = point.y + factor * (shapes[i]->getFrameRect().center.y - point.y);

      shapes[i]->move({new_x, new_y});
    }
  }
}
