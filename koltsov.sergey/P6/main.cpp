#include "composite.hpp"

#include "rectangle.hpp"
#include "xquare.hpp"

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace
{
  void printFigure(const koltsov::Shape& figure, std::size_t number)
  {
    const koltsov::rectangle_t FRAME = figure.getFrameRect();
    std::cout << "Figure " << number << ": area=" << figure.getArea() << ", frame=" << FRAME.width << 'x'
              << FRAME.height << " at (" << FRAME.pos.x << ", " << FRAME.pos.y << ")\n";
  }
}

int main()
{
  double x = 0.0;
  double y = 0.0;
  double coefficient = 0.0;
  if (!(std::cin >> x >> y >> coefficient) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(coefficient)
      || coefficient <= 0.0 || !((std::cin >> std::ws).eof()))
  {
    std::cerr << "invalid scaling parameters\n";
    return EXIT_FAILURE;
  }

  koltsov::Rectangle rectangle(4.0, 2.0, {1.0, 1.0});
  koltsov::Xquare xquare(2.0, {5.0, 1.0});

  koltsov::PolyComposite inner;
  inner.append(rectangle);
  inner.append(xquare);

  koltsov::PolyComposite outer;
  outer.append(static_cast<const koltsov::Shape&>(inner));
  outer.append(koltsov::Rectangle(1.0, 3.0, {8.0, 2.0}));

  koltsov::Shape* const FIGURES[] = {&rectangle, &xquare, &inner, &outer};
  constexpr std::size_t FIGURE_COUNT = sizeof(FIGURES) / sizeof(FIGURES[0]);

  std::cout << std::fixed << std::setprecision(2);
  for (std::size_t index = 0; index < FIGURE_COUNT; ++index)
  {
    printFigure(*FIGURES[index], index + 1);
  }

  koltsov::Composite collection;
  collection.append(static_cast<const koltsov::Composite&>(inner));
  collection.append(static_cast<const koltsov::Composite&>(inner));
  const std::size_t REMOVED = collection.merge();
  std::cout << "Duplicate figures removed: " << REMOVED << '\n';
  return EXIT_SUCCESS;
}
