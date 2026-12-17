#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"
#include <cctype>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>

int main()
{
  try
  {
    constexpr double rect_width = 4.0;
    constexpr double rect_height = 2.0;
    constexpr double rect_x = 2.0;
    constexpr double rect_y = 1.0;

    constexpr double xquare_side = 2.0;
    constexpr double xquare_x = -2.0;
    constexpr double xquare_y = 3.0;

    bakoz::Rectangle rectangle(rect_width, rect_height, bakoz::point_t{rect_x, rect_y});
    bakoz::Xquare xquare(xquare_side, bakoz::point_t{xquare_x, xquare_y});

    bakoz::Shape *shapes[] = {&rectangle, &xquare};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "BEFORE" << "\n";
    bakoz::printShapes(shapes, count);

    bakoz::point_t pivot{0.0, 0.0};
    double k = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> k))
    {
      std::cerr << "ERROR: expected three numbers: x y k" << "\n";
      return 1;
    }

    char tail = '\0';
    while (std::cin.get(tail) && tail != '\n')
    {
      if (!std::isspace(static_cast< unsigned char >(tail)))
      {
        throw std::invalid_argument("unexpected characters after scale");
      }
    }

    bakoz::scaleAll(shapes, count, pivot, k);
    std::cout << "AFTER" << "\n";
    bakoz::printShapes(shapes, count);
  }
  catch (const std::exception &error)
  {
    std::cerr << "ERROR: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
