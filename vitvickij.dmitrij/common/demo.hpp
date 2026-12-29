#ifndef DEMO_HPP
#define DEMO_HPP

#include "diamond.hpp"
#include "rectangle.hpp"
#include "square.hpp"
#include <functional>
#include <cstddef>

namespace vitvickij
{
  using ShapeAccess = std::function< Shape&(std::size_t) >;
  Rectangle makeRectangle();
  Square makeSquare();
  Diamond makeDiamond();
  int runDemo(const ShapeAccess& shape, std::size_t count);
}
#endif
