#include <ctype.h>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "composite-shape.hpp"

namespace malyshev
{
  const std::string inv_inp = "Invalid input";

  constexpr double demo_w = 2.5;
  constexpr double demo_h = 1.0;
  constexpr double demo_x = 1.0;
  constexpr double demo_y = 1.0;

  constexpr double demo_s = 1.1;
  constexpr double demo_qx = 4.0;
  constexpr double demo_qy = 3.0;

  void printShapeDetails(const Shape& shape)
  {
    const malyshev::rectangle_t frame = shape.getFrameRect();
    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << ".\n";
  }

  void printCompositeDetails(const CompositeShape& composite)
  {
    const malyshev::rectangle_t frame = composite.getFrameRect();
    std::cout << "\tTotal frame: width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << "\n";
  }

  void scaleComposite(CompositeShape& composite, const point_t& center, double k)
  {
    if (k != 1.0)
    {
      const point_t old_center = composite.getFrameRect().pos;
      composite.move(center);
      composite.scale(k);
      composite.move(k * (old_center.x - center.x), k * (old_center.y - center.y));
    }
  }
}

int main()
{
  try
  {
    malyshev::Rectangle rectangle(malyshev::demo_w, malyshev::demo_h, {malyshev::demo_x, malyshev::demo_y});
    malyshev::Xquare xquare(malyshev::demo_s, {malyshev::demo_qx, malyshev::demo_qy});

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
      malyshev::printShapeDetails(composite.at(i));
    }
    malyshev::printCompositeDetails(composite);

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

    malyshev::scaleComposite(composite, {x, y}, k);

    std::cout << "After scaling:\n";
    double total_area_after = 0.0;
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "\t" << i + 1 << " area = " << composite.at(i).getArea() << ".\n";
      total_area_after += composite.at(i).getArea();
    }
    std::cout << "\tTotal area = " << total_area_after << ".\n\n";

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "\t" << i + 1 << " frame: ";
      malyshev::printShapeDetails(composite.at(i));
    }
    malyshev::printCompositeDetails(composite);

    composite.remove(0);
  }
  catch (const std::invalid_argument& ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

