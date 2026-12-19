#include "diamond.hpp"
#include "rectangle.hpp"
#include "square.hpp"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace vitvickij
{
  namespace
  {
    constexpr double zero = 0.0;
    constexpr double one = 1.0;
    constexpr double two = 2.0;

    constexpr int first_index = 0;
    constexpr int one_int = 1;
    constexpr int output_precision = 2;
    constexpr int error_code = 1;
    constexpr int success_code = 0;

    constexpr double rectangle_center_x = 0.0;
    constexpr double rectangle_center_y = 0.0;
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;

    constexpr double square_center_x = 3.0;
    constexpr double square_center_y = 1.0;
    constexpr double square_side = 2.0;

    constexpr double diamond_center_x = -2.0;
    constexpr double diamond_center_y = 1.0;
    constexpr double diamond_horizontal_diagonal = 4.0;
    constexpr double diamond_vertical_diagonal = 2.0;

    void scaleAroundPoint(Shape &shape, const point_t &point, double factor)
    {
      const rectangle_t frame = shape.getFrameRect();

      const double dx = (factor - one) * (frame.pos.x - point.x);
      const double dy = (factor - one) * (frame.pos.y - point.y);

      shape.move(dx, dy);
      shape.scale(factor);
    }

    void scaleAll(Shape *const *shapes, int count, const point_t &point, double factor)
    {
      for (int i = first_index; i < count; ++i)
      {
        scaleAroundPoint(*shapes[i], point, factor);
      }
    }

    bool validLineEnd(std::istream &input)
    {
      char ch = 0;
      while (input.get(ch))
      {
        if (ch == '\n')
        {
          return true;
        }
        if (!std::isspace(static_cast< unsigned char >(ch)))
        {
          return false;
        }
      }
      return input.eof();
    }

    void printShape(const Shape &shape, int index)
    {
      const rectangle_t frame = shape.getFrameRect();

      std::cout << "Figure " << index + one_int << ":\n"
                << "  area: " << shape.getArea() << '\n'
                << "  frame rectangle: width = " << frame.width << ", height = " << frame.height << ", center = ("
                << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    void printAll(Shape *const *shapes, int count)
    {
      double total_area = zero;
      double min_x = zero;
      double max_x = zero;
      double min_y = zero;
      double max_y = zero;

      for (int i = first_index; i < count; ++i)
      {
        printShape(*shapes[i], i);

        const rectangle_t frame = shapes[i]->getFrameRect();
        total_area += shapes[i]->getArea();

        const double left = frame.pos.x - frame.width / two;
        const double right = frame.pos.x + frame.width / two;
        const double bottom = frame.pos.y - frame.height / two;
        const double top = frame.pos.y + frame.height / two;

        if (i == first_index)
        {
          min_x = left;
          max_x = right;
          min_y = bottom;
          max_y = top;
        }
        else
        {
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
      }

      std::cout << "Total area: " << total_area << '\n'
                << "Overall frame rectangle: width = " << max_x - min_x << ", height = " << max_y - min_y
                << ", center = (" << (min_x + max_x) / two << ", " << (min_y + max_y) / two << ")\n";
    }
  }

  int run()
  {
    try
    {
      Rectangle rectangle({rectangle_center_x, rectangle_center_y}, rectangle_width, rectangle_height);

      Square square({square_center_x, square_center_y}, square_side);

      Diamond diamond({diamond_center_x, diamond_center_y}, diamond_horizontal_diagonal, diamond_vertical_diagonal);

      Shape *shapes[] = {&rectangle, &square, &diamond};
      const int count = sizeof(shapes) / sizeof(shapes[first_index]);

      std::cout << std::fixed << std::setprecision(output_precision);
      std::cout << "Before scaling:\n";
      printAll(shapes, count);

      point_t reference_point{};
      double factor = zero;

      std::cout << "Enter scaling point (x y) and positive factor: ";

      if (!(std::cin >> reference_point.x >> reference_point.y >> factor) || !std::isfinite(reference_point.x)
          || !std::isfinite(reference_point.y) || !std::isfinite(factor) || factor <= zero || !validLineEnd(std::cin))
      {
        std::cerr << "Error: invalid scaling parameters\n";
        return error_code;
      }

      scaleAll(shapes, count, reference_point, factor);

      std::cout << "After scaling:\n";
      printAll(shapes, count);
    }
    catch (const std::exception &error)
    {
      std::cerr << "Error: " << error.what() << '\n';
      return error_code;
    }

    return success_code;
  }
}

int main()
{
  return vitvickij::run();
}
