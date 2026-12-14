#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <cmath>
#include <cstdlib>
#include <string>
#include <sstream>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/bubble.hpp"
#include "../common/circle.hpp"

namespace koshutin
{
  constexpr double two = 2.0;
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double circle_radius = 3.0;
  constexpr double bubble_radius = 5.0;

  const point_t rectangle_pos = {1.0, 1.0};
  const point_t circle_pos = {-2.0, 4.0};
  const point_t bubble_circle_pos = {0.0, 0.0};
  const point_t bubble_pos = {1.0, 1.0};

  void scaleFromPoint(Shape &, point_t, double);
  void printFrame(const Shape &);
  void printTotalFrame(const Shape *const *, std::size_t);
  void scaleAll(Shape **, std::size_t, point_t, double);
}

int main()
{
  try
  {
    koshutin::Rectangle rectangle(koshutin::rectangle_width, koshutin::rectangle_height, koshutin::rectangle_pos);
    koshutin::Circle circle(koshutin::circle_radius, koshutin::circle_pos);
    koshutin::Bubble bubble(koshutin::bubble_radius, koshutin::bubble_circle_pos, koshutin::bubble_pos);

    koshutin::Shape *shapes[] = {&rectangle, &circle, &bubble};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before:" << "\n";

    std::size_t i = 0;
    double total_area = 0.0;

    for (const koshutin::Shape *const shape : shapes)
    {
      std::cout << ++i << " area = " << shape->getArea() << "\n";
      total_area += shape->getArea();
    }

    std::cout << "Total area = " << total_area << "\n";

    i = 0;
    for (const koshutin::Shape *const shape : shapes)
    {
      std::cout << ++i << " frame: ";
      koshutin::printFrame(*shape);
    }

    koshutin::printTotalFrame(shapes, count);

    std::string line;
    if (!std::getline(std::cin, line))
    {
      throw std::invalid_argument("Invalid input");
    }

    std::istringstream iss(line);
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;

    if (!(iss >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k)
        || !((iss >> std::ws).eof()))
    {
      throw std::invalid_argument("Invalid input");
    }

    koshutin::scaleAll(shapes, count, {x, y}, k);

    std::cout << "After:" << "\n";

    i = 0;
    total_area = 0.0;

    for (const koshutin::Shape *const shape : shapes)
    {
      std::cout << ++i << " area = " << shape->getArea() << "\n";
      total_area += shape->getArea();
    }

    std::cout << "Total area = " << total_area << "\n";

    i = 0;
    for (const koshutin::Shape *const shape : shapes)
    {
      std::cout << ++i << " frame: ";
      koshutin::printFrame(*shape);
    }

    koshutin::printTotalFrame(shapes, count);
  }
  catch (const std::invalid_argument &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }

  return 0;
}

namespace koshutin
{
  void scaleFromPoint(Shape &shape, point_t point, double k)
  {
    const rectangle_t before = shape.getFrameRect();
    shape.move(point);
    const rectangle_t at_target = shape.getFrameRect();
    const double dx = before.pos.x - at_target.pos.x;
    const double dy = before.pos.y - at_target.pos.y;

    shape.scale(k);
    shape.move(dx * k, dy * k);
  }

  void scaleAll(Shape **shapes, std::size_t count, point_t point, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], point, k);
    }
  }

  void printFrame(const Shape &shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << "\n";
  }

  void printTotalFrame(const Shape *const *shapes, std::size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double min_x = frame.pos.x - frame.width / two;
    double max_x = frame.pos.x + frame.width / two;
    double min_y = frame.pos.y - frame.height / two;
    double max_y = frame.pos.y + frame.height / two;

    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();

      const double frame_min_x = frame.pos.x - frame.width / two;
      const double frame_max_x = frame.pos.x + frame.width / two;
      const double frame_min_y = frame.pos.y - frame.height / two;
      const double frame_max_y = frame.pos.y + frame.height / two;

      min_x = (min_x < frame_min_x ? min_x : frame_min_x);
      max_x = (max_x > frame_max_x ? max_x : frame_max_x);
      min_y = (min_y < frame_min_y ? min_y : frame_min_y);
      max_y = (max_y > frame_max_y ? max_y : frame_max_y);
    }

    std::cout << "Total frame: width = " << max_x - min_x;
    std::cout << ", height = " << max_y - min_y;
    std::cout << ", pos_x = " << (min_x + max_x) / two;
    std::cout << ", pos_y = " << (min_y + max_y) / two << "\n";
  }
}
