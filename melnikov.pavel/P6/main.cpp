
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <utility>
#include <cctype>
#include <new>

#include "../common/base-types.hpp"
#include "../common/xquare.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"

namespace melnikov
{
  const double RECTANGLE_WIDTH = 4.0;
  const double RECTANGLE_HEIGHT = 2.0;
  const double XQUARE_SIDE = 3.2;
  const double TWO = 2.0;

  const point_t RECTANGLE_POS = {1.0, 1.0};
  const point_t XQUARE_POS = {0.0, 3.0};

  const std::string MEMORY_OVERFLOW = "Memory allocation error";
  const std::string UNKNOWN_ERR = "Unknown error";
  const std::string INVALID_INPUT = "Invalid input";
  const std::string INVALID_SCALE_FACTOR = "Invalid scale factor";

  const std::string INSERTION_TEST_ERR = "CompositeShape insertion test failed";
  const std::string ACCESS_TEST_ERR = "CompositeShape access test failed";
  const std::string COPY_CONSTRUCTOR_TEST_ERR = "CompositeShape copy constructor test failed";
  const std::string COPY_ASSIGNMENT_TEST_ERR = "CompositeShape copy assignment test failed";
  const std::string MOVE_CONSTRUCTOR_TEST_ERR = "CompositeShape move constructor test failed";
  const std::string MOVE_ASSIGNMENT_TEST_ERR = "CompositeShape move assignment test failed";
  const std::string REMOVAL_TEST_ERR = "CompositeShape removal test failed";
  const std::string CLEAR_TEST_ERR = "CompositeShape clear test failed";

  void scaleShapeFromPoint(Shape &, point_t, double);
  void scaleFromPoint(CompositeShape &, point_t, double);
  void printShape(const Shape &, std::size_t);
  void printComposite(const CompositeShape &);
  void checkCompositeShape();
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
    std::cerr << melnikov::MEMORY_OVERFLOW << '\n';
    return EXIT_FAILURE;
  }
  catch (const std::out_of_range &ex)
  {
    std::cerr << ex.what() << '\n';
    return EXIT_FAILURE;
  }
  catch (const std::exception &ex)
  {
    std::cerr << ex.what() << '\n';
    return EXIT_FAILURE;
  }
  catch (...)
  {
    std::cerr << melnikov::UNKNOWN_ERR << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

namespace melnikov
{
  void scaleShapeFromPoint(Shape &shape, point_t point, double factor)
  {
    const point_t center = shape.getFrameRect().pos;

    shape.move(point.x - center.x, point.y - center.y);
    shape.scale(factor);
    shape.move(factor * (center.x - point.x), factor * (center.y - point.y));
  }

  void scaleFromPoint(CompositeShape &shapes, point_t point, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleShapeFromPoint(shapes.at(i), point, factor);
    }
  }

  void printShape(const Shape &shape, std::size_t index)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Shape " << index << ":\n";
    std::cout << "Area: " << shape.getArea() << '\n';
    std::cout << "Frame rectangle:\n";
    std::cout << "  Width: " << frame.width << '\n';
    std::cout << "  Height: " << frame.height << '\n';
    std::cout << "  Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printComposite(const CompositeShape &shapes)
  {
    double total_area = 0.0;

    double left = 0.0;
    double right = 0.0;
    double top = 0.0;
    double bottom = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.at(i);
      const rectangle_t frame = shape.getFrameRect();

      printShape(shape, i);
      total_area += shape.getArea();

      const double shape_left = frame.pos.x - frame.width / TWO;
      const double shape_right = frame.pos.x + frame.width / TWO;
      const double shape_top = frame.pos.y + frame.height / TWO;
      const double shape_bottom = frame.pos.y - frame.height / TWO;

      if (i == 0)
      {
        left = shape_left;
        right = shape_right;
        top = shape_top;
        bottom = shape_bottom;
      }
      else
      {
        if (shape_left < left)
        {
          left = shape_left;
        }
        if (shape_right > right)
        {
          right = shape_right;
        }
        if (shape_top > top)
        {
          top = shape_top;
        }
        if (shape_bottom < bottom)
        {
          bottom = shape_bottom;
        }
      }
    }

    std::cout << "Total area: " << total_area << '\n';

    if (!shapes.empty())
    {
      std::cout << "Overall frame rectangle:\n";
      std::cout << "  Width: " << right - left << '\n';
      std::cout << "  Height: " << top - bottom << '\n';
      std::cout << "  Center: (" << (left + right) / TWO << ", " << (top + bottom) / TWO << ")\n";
    }
  }

  void checkCompositeShape()
  {
    const Rectangle rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_POS);
    const Xquare xquare(XQUARE_SIDE, XQUARE_POS);

    CompositeShape shapes;
    shapes.append(rectangle);
    shapes.preappend(xquare);
    shapes.add(1, rectangle);

    if (shapes.size() != 3 || shapes.empty())
    {
      throw std::logic_error(INSERTION_TEST_ERR);
    }

    if (&shapes.first() != &shapes.at(0) || &shapes.last() != &shapes.at(2) || &shapes.get(1) != &shapes.at(1))
    {
      throw std::logic_error(ACCESS_TEST_ERR);
    }

    CompositeShape copied(shapes);

    if (copied.size() != shapes.size())
    {
      throw std::logic_error(COPY_CONSTRUCTOR_TEST_ERR);
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      if (&copied.at(i) == &shapes.at(i))
      {
        throw std::logic_error(COPY_CONSTRUCTOR_TEST_ERR);
      }
    }

    CompositeShape assigned;
    assigned = shapes;

    if (assigned.size() != shapes.size())
    {
      throw std::logic_error(COPY_ASSIGNMENT_TEST_ERR);
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      if (&assigned.at(i) == &shapes.at(i))
      {
        throw std::logic_error(COPY_ASSIGNMENT_TEST_ERR);
      }
    }

    CompositeShape moved(std::move(copied));

    if (!copied.empty() || moved.size() != shapes.size())
    {
      throw std::logic_error(MOVE_CONSTRUCTOR_TEST_ERR);
    }

    CompositeShape move_assigned;
    move_assigned = std::move(assigned);

    if (!assigned.empty() || move_assigned.size() != shapes.size())
    {
      throw std::logic_error(MOVE_ASSIGNMENT_TEST_ERR);
    }

    moved.remove(1);
    moved.dropFirst();
    moved.dropLast();

    if (!moved.empty())
    {
      throw std::logic_error(REMOVAL_TEST_ERR);
    }

    move_assigned.clear();

    if (!move_assigned.empty() || move_assigned.size() != 0)
    {
      throw std::logic_error(CLEAR_TEST_ERR);
    }
  }

  void solve()
  {
    checkCompositeShape();

    const Rectangle rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_POS);
    const Xquare xquare(XQUARE_SIDE, XQUARE_POS);

    CompositeShape shapes;
    shapes.append(rectangle);
    shapes.preappend(xquare);
    shapes.add(1, rectangle);

    std::cout << "Before scaling:\n";
    printComposite(shapes);

    point_t point;
    double factor = 0.0;

    if (!(std::cin >> point.x >> point.y >> factor) || !std::isfinite(point.x) || !std::isfinite(point.y)
        || !std::isfinite(factor))
    {
      throw std::invalid_argument(INVALID_INPUT);
    }

    const int next_char = std::cin.peek();

    if (next_char != std::char_traits< char >::eof() && !std::isspace(static_cast< unsigned char >(next_char)))
    {
      throw std::invalid_argument(INVALID_INPUT);
    }

    if (factor <= 0.0)
    {
      throw std::invalid_argument(INVALID_SCALE_FACTOR);
    }

    scaleFromPoint(shapes, point, factor);

    std::cout << "\nAfter scaling:\n";
    printComposite(shapes);
  }
}
