#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "composite-shape.hpp"
#include "polymorphic-composite-shape.hpp"

namespace babikov
{
  constexpr double RECT_WIDTH = 4.0;
  constexpr double RECT_HEIGHT = 2.0;
  constexpr double XQUARE_SIDE = 3.2;

  constexpr double NESTED_RECT_W = 2.0;
  constexpr double NESTED_RECT_H = 1.0;
  constexpr double NESTED_XQ_SIDE = 1.5;
  constexpr double OUTER_RECT_W = 2.5;
  constexpr double OUTER_RECT_H = 1.5;

  const point_t RECT_CENTER = {1.0, 1.0};
  const point_t XQUARE_CENTER = {0.0, 3.0};
  const point_t NESTED_RECT_POS = {-2.0, -1.0};
  const point_t NESTED_XQ_POS = {-1.0, -2.0};
  const point_t OUTER_RECT_POS = {3.0, -1.0};
  const point_t SHARED_RECT_POS = {2.0, 2.0};

  constexpr double HALF_DIV = 2.0;

  void scaleFromPoint(Shape& shape, const point_t& point, double coefficient);
  void scaleAll(CompositeShape& shapes, const point_t& point, double coefficient);

  void printFrame(const Shape& shape);
  void printTotalFrame(const CompositeShape& shapes);
  void printShapes(const CompositeShape& shapes);
  void demonstrateExtra(CompositeShape& shapes);
  void solve();
}

int main()
{
  try
  {
    babikov::solve();
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

namespace babikov
{
  void solve()
  {
    CompositeShape shapes;
    shapes.append(Rectangle(RECT_WIDTH, RECT_HEIGHT, RECT_CENTER));
    shapes.preappend(Xquare(XQUARE_SIDE, XQUARE_CENTER));

    demonstrateExtra(shapes);

    std::cout << "Before scaling:\n";
    printShapes(shapes);

    double x = 0.0;
    double y = 0.0;
    double coefficient = 0.0;

    std::cout << "\nEnter scaling point coordinates and coefficient:\n";

    if (!(std::cin >> x >> y >> coefficient))
    {
      throw std::invalid_argument("Invalid input");
    }

    const int next_char = std::cin.peek();
    const bool is_eof = next_char == std::char_traits< char >::eof();
    const bool is_space = std::isspace(static_cast< unsigned char >(next_char));
    const bool valid_delim = is_eof || is_space;

    const bool valid_nums = std::isfinite(x) && std::isfinite(y);
    const bool valid_coef = std::isfinite(coefficient) && coefficient > 0.0;

    if (!valid_delim || !valid_nums || !valid_coef)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    scaleAll(shapes, {x, y}, coefficient);

    std::cout << "\nAfter scaling:\n";
    printShapes(shapes);
  }

  void demonstrateExtra(CompositeShape& shapes)
  {
    PolymorphicCompositeShape nested;
    nested.append(Rectangle(NESTED_RECT_W, NESTED_RECT_H, NESTED_RECT_POS));
    nested.append(Xquare(NESTED_XQ_SIDE, NESTED_XQ_POS));

    PolymorphicCompositeShape outer;
    const Shape& nested_shape = nested;
    outer.append(nested_shape);
    outer.append(Rectangle(OUTER_RECT_W, OUTER_RECT_H, OUTER_RECT_POS));

    CompositeShape extra_batch;
    Shape* const shared_rect = new Rectangle(1.0, 1.0, SHARED_RECT_POS);
    extra_batch.append(shared_rect);
    extra_batch.merge(shared_rect);

    const Shape& outer_shape = outer;
    shapes.append(outer_shape);
    shapes.merge(std::move(extra_batch));
  }

  void scaleFromPoint(Shape& shape, const point_t& point, double coefficient)
  {
    const rectangle_t frame = shape.getFrameRect();

    const double new_x = point.x + coefficient * (frame.pos.x - point.x);
    const double new_y = point.y + coefficient * (frame.pos.y - point.y);

    if (!std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Invalid resulting coordinates");
    }

    shape.scale(coefficient);
    shape.move({new_x, new_y});
  }

  void scaleAll(CompositeShape& shapes, const point_t& point, double coefficient)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleFromPoint(shapes.at(i), point, coefficient);
    }
  }

  void printFrame(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "width = " << frame.width << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printTotalFrame(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("No shapes to calculate");
    }

    rectangle_t frame = shapes.first().getFrameRect();

    double min_x = frame.pos.x - frame.width / HALF_DIV;
    double max_x = frame.pos.x + frame.width / HALF_DIV;
    double min_y = frame.pos.y - frame.height / HALF_DIV;
    double max_y = frame.pos.y + frame.height / HALF_DIV;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      frame = shapes.at(i).getFrameRect();

      const double left = frame.pos.x - frame.width / HALF_DIV;
      const double right = frame.pos.x + frame.width / HALF_DIV;
      const double bottom = frame.pos.y - frame.height / HALF_DIV;
      const double top = frame.pos.y + frame.height / HALF_DIV;

      if (left < min_x)
      {
        min_x = left;
      }

      if (right > max_x)
      {
        max_x = right;
      }

      if (bottom < min_y)
      {
        min_y = bottom;
      }

      if (top > max_y)
      {
        max_y = top;
      }
    }

    const double total_w = max_x - min_x;
    const double total_h = max_y - min_y;
    const double cx = (min_x + max_x) / HALF_DIV;
    const double cy = (min_y + max_y) / HALF_DIV;

    std::cout << "Total frame: width = " << total_w << ", height = " << total_h;
    std::cout << ", center = (" << cx << ", " << cy << ")\n";
  }

  void printShapes(const CompositeShape& shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& current = shapes.at(i);

      std::cout << "\nShape " << i + 1 << ":\n";
      std::cout << "Area = " << current.getArea() << '\n';

      total_area += current.getArea();

      std::cout << "Frame: ";
      printFrame(current);
    }

    std::cout << "\nTotal area = " << total_area << '\n';
    printTotalFrame(shapes);
  }
}

