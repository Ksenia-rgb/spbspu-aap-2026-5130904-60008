#include "composite.hpp"

#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"

#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace koltsov
{
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 2.0;
  constexpr point_t RECTANGLE_POSITION = {1.0, 1.0};
  constexpr double XQUARE_SIDE = 2.0;
  constexpr point_t XQUARE_POSITION = {5.0, 1.0};
  constexpr double EXTRA_RECTANGLE_WIDTH = 1.0;
  constexpr double EXTRA_RECTANGLE_HEIGHT = 3.0;
  constexpr point_t EXTRA_RECTANGLE_POSITION = {8.0, 2.0};
  constexpr int DECIMAL_PRECISION = 2;
  constexpr const char* INVALID_INPUT = "invalid scaling parameters";

  PolyComposite makeFigures();
  bool atEndOfInputLine(std::istream& input);
  void printFrame(const rectangle_t& frame);
  void printFigures(const PolyComposite& figures);
  void scaleFigures(Shape& figures, point_t position, double coefficient);
}

int main()
{
  try
  {
    koltsov::PolyComposite figures = koltsov::makeFigures();
    std::cout << std::fixed << std::setprecision(koltsov::DECIMAL_PRECISION);
    std::cout << "Before scaling:\n";
    koltsov::printFigures(figures);

    koltsov::point_t position = {0.0, 0.0};
    double coefficient = 0.0;
    if (!(std::cin >> position.x) || !std::isspace(std::cin.peek()) || !(std::cin >> position.y)
        || !std::isspace(std::cin.peek()) || !(std::cin >> coefficient) || !std::isfinite(position.x)
        || !std::isfinite(position.y) || !std::isfinite(coefficient) || coefficient <= 0.0
        || !koltsov::atEndOfInputLine(std::cin))
    {
      throw std::invalid_argument(koltsov::INVALID_INPUT);
    }

    koltsov::scaleFigures(figures, position, coefficient);

    std::cout << "\nAfter scaling:\n";
    koltsov::printFigures(figures);

    koltsov::Composite duplicates;
    duplicates.append(static_cast< const koltsov::Composite& >(figures));
    const std::size_t REMOVED = figures.merge(duplicates);
    std::cout << "Duplicate figures removed: " << REMOVED << '\n';
  }
  catch (const std::exception& exception)
  {
    std::cerr << exception.what() << '\n';
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

namespace koltsov
{
  PolyComposite makeFigures()
  {
    const Rectangle RECTANGLE(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_POSITION);
    const Xquare XQUARE(XQUARE_SIDE, XQUARE_POSITION);

    PolyComposite inner;
    inner.append(RECTANGLE);
    inner.append(XQUARE);

    PolyComposite outer;
    outer.append(static_cast< const Shape& >(inner));
    outer.append(Rectangle(EXTRA_RECTANGLE_WIDTH, EXTRA_RECTANGLE_HEIGHT, EXTRA_RECTANGLE_POSITION));

    PolyComposite figures;
    figures.append(RECTANGLE);
    figures.append(XQUARE);
    figures.append(static_cast< const Shape& >(outer));
    return figures;
  }

  bool atEndOfInputLine(std::istream& input)
  {
    auto next = input.peek();
    while (next != '\n' && std::isspace(next))
    {
      input.get();
      next = input.peek();
    }
    return next == '\n' || input.eof();
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << frame.width << 'x' << frame.height << " at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printFigures(const PolyComposite& figures)
  {
    for (std::size_t index = 0; index < figures.size(); ++index)
    {
      const Shape& figure = figures.get(index);
      std::cout << "Figure " << index + 1 << ": area=" << figure.getArea() << ", frame=";
      printFrame(figure.getFrameRect());
    }
    std::cout << "Total area: " << figures.getArea() << '\n';
    std::cout << "Total frame rectangle: ";
    printFrame(figures.getFrameRect());
  }

  void scaleFigures(Shape& figures, point_t position, double coefficient)
  {
    const point_t CENTER = figures.getFrameRect().pos;
    const point_t NEW_CENTER = {
        position.x + coefficient * (CENTER.x - position.x),
        position.y + coefficient * (CENTER.y - position.y),
    };
    figures.move(NEW_CENTER);
    figures.scale(coefficient);
  }
}
