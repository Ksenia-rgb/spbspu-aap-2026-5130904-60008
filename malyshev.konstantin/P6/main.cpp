#include <ctype.h>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include "base-types.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"
#include "composite-shape.hpp"

namespace malyshev
{
  const std::string inv_inp = "Invalid input";
  constexpr double rect_w = 2.5;
  constexpr double rect_h = 1.0;
  constexpr double rect_x = 1.0;
  constexpr double rect_y = 1.0;

  constexpr double xquare_s = 1.1;
  constexpr double xquare_x = 4.0;
  constexpr double xquare_y = 3.0;

  void printFrame(const Shape &shape);
  void printTotalFrame(const CompositeShape &composite);
}

int main()
{
  try
  {
    malyshev::Rectangle rectangle(malyshev::rect_w, malyshev::rect_h, {malyshev::rect_x, malyshev::rect_y});
    malyshev::Xquare xquare(malyshev::xquare_s, {malyshev::xquare_x, malyshev::xquare_y});

    malyshev::CompositeShape composite;
    composite.append(&rectangle);
    composite.append(&xquare);

    std::cout << "Before scaling:\n";

    double total_area_before = 0.0;
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "\t" << i + 1 << " area = " << composite.at(i).getArea() << ".\n";
      total_area_before += composite.at(i).getArea();
    }
    std::cout << "\tTotal area = " << total_area_before << ".\n";
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      malyshev::printFrame(composite.at(i));
    }
    malyshev::printTotalFrame(composite);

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

    if (k != 1.0)
    {
      for (std::size_t i = 0; i < composite.size(); ++i)
      {
        const malyshev::point_t old_center = composite.at(i).getFrameRect().pos;
        const double new_x = x + k * (old_center.x - x);
        const double new_y = y + k * (old_center.y - y);

        composite.at(i).move({new_x, new_y});
        composite.at(i).scale(k);
      }
    }

    // Создаем константную ссылку, так как объект composite далее не изменяется
    const malyshev::CompositeShape &const_composite = composite;

    std::cout << "After scaling:\n";
    double total_area_after = 0.0;
    for (std::size_t i = 0; i < const_composite.size(); ++i)
    {
      std::cout << "\t" << i + 1 << " area = " << const_composite.at(i).getArea() << ".\n";
      total_area_after += const_composite.at(i).getArea();
    }
    std::cout << "\tTotal area = " << total_area_after << ".\n\n";

    for (std::size_t i = 0; i < const_composite.size(); ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      malyshev::printFrame(const_composite.at(i));
    }
    malyshev::printTotalFrame(const_composite);
  }
  catch (const std::invalid_argument &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

void malyshev::printFrame(const Shape &shape)
{
  const rectangle_t frame = shape.getFrameRect();
  std::cout << "width = " << frame.width;
  std::cout << ", height = " << frame.height;
  std::cout << ", pos_x = " << frame.pos.x;
  std::cout << ", pos_y = " << frame.pos.y << ".\n";
}

void malyshev::printTotalFrame(const CompositeShape &composite)
{
  const rectangle_t frame = composite.getFrameRect();
  std::cout << "\tTotal frame: width = " << frame.width;
  std::cout << ", height = " << frame.height;
  std::cout << ", pos_x = " << frame.pos.x;
  std::cout << ", pos_y = " << frame.pos.y << "\n";
}

