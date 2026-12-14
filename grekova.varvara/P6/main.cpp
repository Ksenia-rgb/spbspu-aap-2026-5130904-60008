#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>

#include "../common/constants.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "composite.hpp"

namespace grekova
{
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double xquare_side = 3.2;
  constexpr double xquare_x = 5.0;
  constexpr double extra_rectangle_height = 3.0;
  constexpr double extra_rectangle_x = 8.0;

  void printFigure(const Shape &figure, std::size_t number);
  bool readScalingParams(double &dx, double &dy, double &factor);
  void scaleCollection(Composite &collection, double pivot_x, double pivot_y, double factor);
  void printCollection(const PolyComposite &collection, const char *title);
}

int main()
{
  const grekova::Rectangle rectangle({1.0, 1.0}, grekova::rectangle_width, grekova::rectangle_height);
  const grekova::Xquare xquare({grekova::xquare_x, 1.0}, grekova::xquare_side);

  grekova::PolyComposite inner;
  inner.append(rectangle);
  inner.append(xquare);

  grekova::PolyComposite outer;
  outer.append(static_cast< const grekova::Shape & >(inner));
  outer.append(grekova::Rectangle(
      {grekova::extra_rectangle_x, grekova::rectangle_height}, 1.0, grekova::extra_rectangle_height));

  grekova::PolyComposite collection;
  collection.append(static_cast< const grekova::Shape & >(outer));
  collection.append(grekova::Rectangle({0.0, 0.0}, grekova::TWO, grekova::TWO));

  std::cout << std::fixed << std::setprecision(2);

  grekova::printCollection(collection, "Before scaling and moving");

  double dx = 0.0, dy = 0.0, factor = 0.0;
  if (!grekova::readScalingParams(dx, dy, factor))
  {
    std::cerr << "invalid scaling parameters\n";
    return EXIT_FAILURE;
  }

  std::cout << "\nApplying scaling (factor=" << factor << ") relative to point (" << dx << ", " << dy << ")\n";

  grekova::scaleCollection(collection, dx, dy, factor);

  grekova::printCollection(collection, "\nAfter scaling and moving");

  return EXIT_SUCCESS;
}

namespace grekova
{
  void printFigure(const Shape &figure, std::size_t number)
  {
    const rectangle_t FRAME = figure.getFrameRect();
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
    if (std::cin.peek() != '\n' && std::cin.peek() != std::char_traits< char >::eof())
    {
      return false;
    }
    return true;
  }

  void scaleCollection(Composite &collection, double pivot_x, double pivot_y, double factor)
  {
    const point_t PIVOT{pivot_x, pivot_y};

    for (std::size_t i = 0; i < collection.size(); ++i)
    {
      Shape &shape = collection.at(i);
      const point_t OLD_CENTER = shape.getFrameRect().center;
      const point_t NEW_CENTER{
          PIVOT.x + factor * (OLD_CENTER.x - PIVOT.x), PIVOT.y + factor * (OLD_CENTER.y - PIVOT.y)};
      shape.move(NEW_CENTER);
      shape.scale(factor);
    }
  }

  void printCollection(const PolyComposite &collection, const char *title)
  {
    std::cout << title << '\n';
    for (std::size_t i = 0; i < collection.size(); ++i)
    {
      printFigure(collection.at(i), i + 1);
    }
    const rectangle_t FRAME = collection.getFrameRect();
    std::cout << "Collection total: area=" << collection.getArea() << ", frame=" << FRAME.width << 'x' << FRAME.height
              << " at (" << FRAME.center.x << ", " << FRAME.center.y << ")\n";
  }
}
