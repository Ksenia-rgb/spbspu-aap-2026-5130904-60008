#include "composite.hpp"

#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace
{
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 2.0;
  constexpr double XQUARE_SIDE = 2.0;
  constexpr double XQUARE_X = 5.0;
  constexpr double EXTRA_RECTANGLE_HEIGHT = 3.0;
  constexpr double EXTRA_RECTANGLE_X = 8.0;

  void printFigure(const koltsov::Shape& figure, std::size_t number)
  {
    const koltsov::rectangle_t FRAME = figure.getFrameRect();
    std::cout << "Figure " << number << ": area=" << figure.getArea() << ", frame=" << FRAME.width << 'x'
              << FRAME.height << " at (" << FRAME.pos.x << ", " << FRAME.pos.y << ")\n";
  }
}

int main()
{
  double scaling_parameters[3] = {0.0, 0.0, 0.0};
  const bool VALID_INPUT = (std::cin >> scaling_parameters[0] >> scaling_parameters[1] >> scaling_parameters[2])
      && std::isfinite(scaling_parameters[0]) && std::isfinite(scaling_parameters[1])
      && std::isfinite(scaling_parameters[2]) && scaling_parameters[2] > 0.0 && ((std::cin >> std::ws).eof());

  koltsov::Rectangle rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, {1.0, 1.0});
  koltsov::Xquare xquare(XQUARE_SIDE, {XQUARE_X, 1.0});

  koltsov::PolyComposite inner;
  inner.append(rectangle);
  inner.append(xquare);

  koltsov::PolyComposite outer;
  outer.append(static_cast< const koltsov::Shape& >(inner));
  outer.append(koltsov::Rectangle(1.0, EXTRA_RECTANGLE_HEIGHT, {EXTRA_RECTANGLE_X, RECTANGLE_HEIGHT}));

  koltsov::Shape* const FIGURES[] = {&rectangle, &xquare, &inner, &outer};
  constexpr std::size_t FIGURE_COUNT = sizeof(FIGURES) / sizeof(FIGURES[0]);

  std::cout << std::fixed << std::setprecision(2);
  for (std::size_t index = 0; index < FIGURE_COUNT; ++index)
  {
    printFigure(*FIGURES[index], index + 1);
  }

  koltsov::Composite collection;
  collection.append(static_cast< const koltsov::Composite& >(inner));
  collection.append(static_cast< const koltsov::Composite& >(inner));
  const std::size_t REMOVED = collection.merge();
  std::cout << "Duplicate figures removed: " << REMOVED << '\n';

  if (!VALID_INPUT)
  {
    std::cerr << "invalid scaling parameters\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
