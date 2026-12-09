#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include "../common/base-types_P6.hpp"
#include "../common/rectangle_P6.hpp"
#include "../common/xquare_P6.hpp"
#include "composite-shape.hpp"

namespace melnikov
{
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 2.0;
  constexpr double XQUARE_SIDE = 3.2;
  constexpr double TEN = 10.0;

  const point_t XQUARE_POS = {0.0, 3.0};
  const point_t RECTANGLE_POS = {1.0, 1.0};

  const std::string MEMORY_OVERFLOW = "Out of memory";
  const std::string UNKNOWN_ERR = "Some error";

  void solve();
}

int main()
{
  try
  {
    melnikov::solve();
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << melnikov::MEMORY_OVERFLOW << "\n";
    return EXIT_FAILURE;
  }
  catch (const std::out_of_range &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }
  catch (...)
  {
    std::cerr << melnikov::UNKNOWN_ERR << "\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

namespace melnikov
{
  void solve()
  {
    const Rectangle rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_POS);
    const Xquare xquare(XQUARE_SIDE, XQUARE_POS);

    CompositeShape composite;

    composite.append(rectangle);
    composite.preappend(xquare);
    composite.add(1, rectangle);

    std::cout << "Size: " << composite.size() << '\n';
    std::cout << "First area: " << composite.first().getArea() << '\n';
    std::cout << "Last area: " << composite.last().getArea() << '\n';
    std::cout << "Element 1 area: " << composite.at(1).getArea() << '\n';
    std::cout << "Element 0 area: " << composite.get(0).getArea() << '\n';

    CompositeShape copied(composite);
    CompositeShape assigned;
    assigned = composite;

    copied.at(0).move(TEN, TEN);

    composite.remove(1);
    composite.dropFirst();
    composite.dropLast();

    composite.clear();

    std::cout << "Final size: " << composite.size() << '\n';
    std::cout << "Is empty: " << composite.empty() << '\n';
  }
}
