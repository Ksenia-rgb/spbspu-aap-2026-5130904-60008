#include <demo.hpp>

int main()
{
  auto rectangle = vitvickij::makeRectangle();
  auto square = vitvickij::makeSquare();
  auto diamond = vitvickij::makeDiamond();
  vitvickij::Shape* const shapes[] = {&rectangle, &square, &diamond};
  return vitvickij::runDemo(
      [&shapes](std::size_t i) -> vitvickij::Shape&
      {
        return *shapes[i];
      },
      3);
}
