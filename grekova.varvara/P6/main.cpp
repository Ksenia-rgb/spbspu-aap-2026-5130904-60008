#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <iterator>

#include "../common/constants.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "composite.hpp"

namespace
{
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double xquare_side = 3.2;
  constexpr double xquare_x = 5.0;
  constexpr double extra_rectangle_height = 3.0;
  constexpr double extra_rectangle_x = 8.0;

  void printFigure(const grekova::Shape &figure, std::size_t number);

  bool readScalingParams(double &dx, double &dy, double &factor);
}

int main()
{
  grekova::Rectangle rectangle({1.0, 1.0}, rectangle_width, rectangle_height);

  grekova::Xquare xquare({xquare_x, 1.0}, xquare_side);

  grekova::PolyComposite inner;
  inner.append(rectangle);
  inner.append(xquare);

  grekova::PolyComposite outer;
  outer.append(static_cast< const grekova::Shape & >(inner));
  outer.append(grekova::Rectangle({extra_rectangle_x, rectangle_height}, 1.0, extra_rectangle_height));

  grekova::PolyComposite collection;
  collection.append(static_cast< const grekova::Shape & >(outer));
  collection.append(grekova::Rectangle({0.0, 0.0}, grekova::TWO, grekova::TWO));

  grekova::Shape *const figures[] = {&rectangle, &xquare, &inner, &outer, &collection};
  constexpr std::size_t figure_count = sizeof(figures) / sizeof(figures[0]);

  std::cout << std::fixed << std::setprecision(2);

  std::cout << "Before scaling and moving\n";
  for (std::size_t index = 0; index < figure_count; ++index)
  {
    printFigure(*figures[index], index + 1);
  }

  double dx = 0.0, dy = 0.0, factor = 0.0;
  if (!readScalingParams(dx, dy, factor))
  {
    std::cerr << "invalid scaling parameters\n";
    return EXIT_FAILURE;
  }

  std::cout << "\nApplying scaling (factor=" << factor << ") and moving (dx=" << dx << ", dy=" << dy << ")\n";

  collection.scale(factor);
  collection.move(dx, dy);

  std::cout << "\nAfter scaling and moving\n";
  for (std::size_t index = 0; index < figure_count; ++index)
  {
    printFigure(*figures[index], index + 1);
  }

  return EXIT_SUCCESS;
}

namespace
{
  void printFigure(const grekova::Shape &figure, std::size_t number)
  {
    const grekova::rectangle_t FRAME = figure.getFrameRect();
    std::cout << "Figure " << number << ": area=" << figure.getArea() << ", frame=" << FRAME.width << 'x'
              << FRAME.height << " at (" << FRAME.center.x << ", " << FRAME.center.y << ")\n";
  }

  bool readScalingParams(double &dx, double &dy, double &factor)
  {
    if (!(std::cin >> dx >> dy >> factor))
    {
      return false;
    }
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      return false;
    }
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      return false;
    }

    std::cin >> std::ws;
    return std::cin.eof();
  }
}
