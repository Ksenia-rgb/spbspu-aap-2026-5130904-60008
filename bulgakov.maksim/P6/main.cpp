#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

#include "composite-shape.hpp"
#include "polymorphic-composite-shape.hpp"
#include "shape-utils.hpp"

#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"

int main()
{
  constexpr int kPrecision = 2;
  constexpr double kRectangleWidth = 4.0;
  constexpr double kRectangleHeight = 2.0;
  constexpr double kSquareSide = 3.0;
  constexpr double kDiamondHorizontalDiagonal = 6.0;
  constexpr double kDiamondVerticalDiagonal = 4.0;
  constexpr double kSquareCenterX = -2.0;
  constexpr double kDiamondCenterX = 3.0;

  try
  {
    const bulgakov::Rectangle rectangle(kRectangleWidth, kRectangleHeight, {0.0, 0.0});
    const bulgakov::Square square(kSquareSide, {kSquareCenterX, 1.0});
    const bulgakov::Diamond diamond(kDiamondHorizontalDiagonal, kDiamondVerticalDiagonal, {kDiamondCenterX, 1.0});

    bulgakov::CompositeShape inner_items;
    inner_items.append(rectangle);
    inner_items.append(diamond);
    const bulgakov::PolymorphicCompositeShape inner_composite(std::move(inner_items));

    bulgakov::CompositeShape middle_items;
    middle_items.append(square);
    middle_items.append(static_cast< const bulgakov::Shape & >(inner_composite));
    const bulgakov::PolymorphicCompositeShape middle_composite(std::move(middle_items));

    bulgakov::CompositeShape shapes;
    shapes.append(static_cast< const bulgakov::Shape & >(middle_composite));
    shapes.append(rectangle);

    std::cout << std::fixed << std::setprecision(kPrecision);
    std::cout << "BEFORE\n";
    bulgakov::printShapes(std::cout, shapes);

    bulgakov::point_t pivot{};
    double coefficient = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> coefficient))
    {
      std::cerr << "ERROR: enter three numbers: x y k\n";
      return 1;
    }
    const std::string trailing_input = []()
    {
      std::string input;
      std::getline(std::cin, input);
      return input;
    }();
    if (trailing_input.find_first_not_of(" \t\r") != std::string::npos)
    {
      throw std::invalid_argument("Unexpected characters after scale parameters");
    }

    bulgakov::scaleAll(shapes, pivot, coefficient);

    std::cout << "AFTER\n";
    bulgakov::printShapes(std::cout, shapes);
  }
  catch (const std::exception &error)
  {
    std::cerr << "ERROR: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
