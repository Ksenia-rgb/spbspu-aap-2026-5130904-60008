#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"

namespace melnikov
{
  const std::string inv_inp = "Invalid input";

  constexpr double two = 2.0;
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double xquare_side = 3.2;
  const point_t xquare_pos = {0.0, 3.0};
  const point_t rectangle_pos = {1.0, 1.0};

  void solve();
  void scaleFromPoint(Shape &, point_t, double);
  void printFrame(Shape &);
  void printTotalFrame(Shape **, std::size_t);
  void scaleAll(Shape **, std::size_t, point_t, double);
}

int main()
{
  try
  {
    melnikov::solve();
  }
  catch (const std::invalid_argument &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }

  return 0;
}

namespace melnikov
{
  void solve()
  {
    Rectangle rectangle(rectangle_width, rectangle_height, rectangle_pos);
    Xquare xquare(xquare_side, xquare_pos);

    Shape *shapes[] = {&rectangle, &xquare};

    std::cout << "Before:\n";

    std::size_t i = 0;
    double total_area = 0.0;

    for (Shape *const shape : shapes)
    {
      std::cout << "\t" << ++i << " area = " << shape->getArea() << ".\n";
      total_area += shape->getArea();
    }

    std::cout << "\tTotal area = " << total_area << ".\n\n";

    i = 0;
    for (Shape *const shape : shapes)
    {
      std::cout << "\t" << ++i << " frame: ";
      printFrame(*shape);
    }

    printTotalFrame(shapes, sizeof(shapes) / sizeof(shapes[0]));

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;

    if (!(std::cin >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k)
        || !((std::cin >> std::ws).eof()))
    {
      throw std::invalid_argument(inv_inp);
    }

    scaleAll(shapes, sizeof(shapes) / sizeof(shapes[0]), {x, y}, k);

    std::cout << "After:\n";

    i = 0;
    total_area = 0.0;

    for (Shape *const shape : shapes)
    {
      std::cout << "\t" << ++i << " area = " << shape->getArea() << ".\n";
      total_area += shape->getArea();
    }

    std::cout << "\tTotal area = " << total_area << ".\n\n";

    i = 0;
    for (Shape *const shape : shapes)
    {
      std::cout << "\t" << ++i << " frame: ";
      printFrame(*shape);
    }

    printTotalFrame(shapes, sizeof(shapes) / sizeof(shapes[0]));
  }

  void scaleFromPoint(Shape &shape, point_t point, double k)
  {
    shape.scale(k);

    const double new_x = point.x + k * (shape.getFrameRect().pos.x - point.x);
    const double new_y = point.y + k * (shape.getFrameRect().pos.y - point.y);

    shape.move({new_x, new_y});
  }

  void scaleAll(Shape **shapes, std::size_t count, point_t point, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], point, k);
    }
  }

  void printFrame(Shape &shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << ".\n";
  }

  void printTotalFrame(Shape **shapes, std::size_t count)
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

    std::cout << "\tTotal frame: width = " << max_x - min_x;
    std::cout << ", height = " << max_y - min_y;
    std::cout << ", pos_x = " << (min_x + max_x) / two;
    std::cout << ", pos_y = " << (min_y + max_y) / two << "\n";
  }
}
