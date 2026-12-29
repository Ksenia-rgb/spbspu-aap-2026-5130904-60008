#include "composite-shape.hpp"
#include <demo.hpp>
#include <iostream>
#include <stdexcept>

int main()
{
  try
  {
    vitvickij::CompositeShape shapes;
    shapes.append(vitvickij::makeRectangle());
    shapes.append(vitvickij::makeSquare());
    shapes.append(vitvickij::makeDiamond());
    return vitvickij::runDemo(
        [&shapes](std::size_t i) -> vitvickij::Shape&
        {
          return shapes.at(i);
        },
        shapes.size());
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
}
