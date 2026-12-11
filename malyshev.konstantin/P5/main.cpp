#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include <base-types.hpp>
#include <rectangle.hpp>
#include <shape.hpp>
#include <xquare.hpp>

namespace malyshev
{
  const std::string inv_inp = "Invalid input";
  constexpr double two = 2.0;

  constexpr double rect_w = 2.5;
  constexpr double rect_h = 1.0;
  constexpr double rect_x = 1.0;
  constexpr double rect_y = 1.0;

  constexpr double xquare_s = 1.1;
  constexpr double xquare_x = 4.0;
  constexpr double xquare_y = 3.0;

  void scaleAllFromPoint(Shape **shapes, std::size_t count, point_t point, double k);
  void printFrame(Shape &shape);
  void printTotalFrame(Shape **shapes, std::size_t count);
}

int main()
{
  try
  {
    malyshev::Rectangle rectangle(malyshev::rect_w, malyshev::rect_h, {malyshev::rect_x, malyshev::rect_y});
    malyshev::Xquare xquare(malyshev::xquare_s, {malyshev::xquare_x, malyshev::xquare_y});

    malyshev::Shape *shapes[] = {&rectangle, &xquare};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";

    double total_area_before = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " area = " << shapes[i]->getArea() << ".\n";
      total_area_before += shapes[i]->getArea();
    }
    std::cout << "\tTotal area = " << total_area_before << ".\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      malyshev::printFrame(*shapes[i]);
    }
    malyshev::printTotalFrame(shapes, count);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;

    if (!(std::cin >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(malyshev::inv_inp);
    }

    char next_char = '\0';
    while (std::cin.get(next_char) && next_char != '\n')
    {
      if (!std::isspace(static_cast< unsigned char >(next_char)))
      {
        throw std::invalid_argument(malyshev::inv_inp);
      }
    }

    malyshev::scaleAllFromPoint(shapes, count, {x, y}, k);

    std::cout << "After scaling:\n";
    double total_area_after = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " area = " << shapes[i]->getArea() << ".\n";
      total_area_after += shapes[i]->getArea();
    }
    std::cout << "\tTotal area = " << total_area_after << ".\n\n";

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      malyshev::printFrame(*shapes[i]);
    }
    malyshev::printTotalFrame(shapes, count);
  }
  catch (const std::invalid_argument &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

void malyshev::scaleAllFromPoint(Shape **shapes, std::size_t count, point_t point, double k)
{
  if (k == 1.0)
  {
    return;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t old_center = shapes[i]->getFrameRect().pos;
    const double new_x = point.x + k * (old_center.x - point.x);
    const double new_y = point.y + k * (old_center.y - point.y);

    shapes[i]->move({new_x, new_y});
    shapes[i]->scale(k);
  }
}

void malyshev::printFrame(Shape &shape)
{
  const rectangle_t frame = shape.getFrameRect();
  std::cout << "width = " << frame.width;
  std::cout << ", height = " << frame.height;
  std::cout << ", pos_x = " << frame.pos.x;
  std::cout << ", pos_y = " << frame.pos.y << ".\n";
}

void malyshev::printTotalFrame(Shape **shapes, std::size_t count)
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
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include <base-types.hpp>
#include <rectangle.hpp>
#include <shape.hpp>
#include <xquare.hpp>

namespace malyshev
{
  const std::string inv_inp = "Invalid input";
  constexpr double two = 2.0;

  constexpr double rect_w = 2.5;
  constexpr double rect_h = 1.0;
  constexpr double rect_x = 1.0;
  constexpr double rect_y = 1.0;

  constexpr double xquare_s = 1.1;
  constexpr double xquare_x = 4.0;
  constexpr double xquare_y = 3.0;

  void scaleAllFromPoint(Shape **shapes, std::size_t count, point_t point, double k);
  void printFrame(Shape &shape);
  void printTotalFrame(Shape **shapes, std::size_t count);
}

int main()
{
  try
  {
    malyshev::Rectangle rectangle(malyshev::rect_w, malyshev::rect_h, {malyshev::rect_x, malyshev::rect_y});
    malyshev::Xquare xquare(malyshev::xquare_s, {malyshev::xquare_x, malyshev::xquare_y});

    malyshev::Shape *shapes[] = {&rectangle, &xquare};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";

    double total_area_before = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " area = " << shapes[i]->getArea() << ".\n";
      total_area_before += shapes[i]->getArea();
    }
    std::cout << "\tTotal area = " << total_area_before << ".\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      malyshev::printFrame(*shapes[i]);
    }
    malyshev::printTotalFrame(shapes, count);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;

    if (!(std::cin >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(malyshev::inv_inp);
    }

    char next_char = '\0';
    while (std::cin.get(next_char) && next_char != '\n')
    {
      if (!std::isspace(static_cast< unsigned char >(next_char)))
      {
        throw std::invalid_argument(malyshev::inv_inp);
      }
    }

    malyshev::scaleAllFromPoint(shapes, count, {x, y}, k);

    std::cout << "After scaling:\n";
    double total_area_after = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " area = " << shapes[i]->getArea() << ".\n";
      total_area_after += shapes[i]->getArea();
    }
    std::cout << "\tTotal area = " << total_area_after << ".\n\n";

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      malyshev::printFrame(*shapes[i]);
    }
    malyshev::printTotalFrame(shapes, count);
  }
  catch (const std::invalid_argument &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

void malyshev::scaleAllFromPoint(Shape **shapes, std::size_t count, point_t point, double k)
{
  if (k == 1.0)
  {
    return;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t old_center = shapes[i]->getFrameRect().pos;
    const double new_x = point.x + k * (old_center.x - point.x);
    const double new_y = point.y + k * (old_center.y - point.y);

    shapes[i]->move({new_x, new_y});
    shapes[i]->scale(k);
  }
}

void malyshev::printFrame(Shape &shape)
{
  const rectangle_t frame = shape.getFrameRect();
  std::cout << "width = " << frame.width;
  std::cout << ", height = " << frame.height;
  std::cout << ", pos_x = " << frame.pos.x;
  std::cout << ", pos_y = " << frame.pos.y << ".\n";
}

void malyshev::printTotalFrame(Shape **shapes, std::size_t count)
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

