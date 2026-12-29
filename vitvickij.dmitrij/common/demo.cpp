#include "demo.hpp"
#include "geometry.hpp"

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

    void printShape(const Shape &shape, std::size_t index)
    {
      const rectangle_t frame = shape.getFrameRect();

      std::cout << "Figure " << index + one_int << ":\n"
                << "  area: " << shape.getArea() << '\n'
                << "  frame rectangle: width = " << frame.width << ", height = " << frame.height << ", center = ("
                << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    void printAll(const ShapeAccess &shape, std::size_t count)
    {
      double total_area = zero;
      for (std::size_t i = first_index; i < count; ++i)
      {
        printShape(shape(i), i);
        total_area += shape(i).getArea();
      }
      const rectangle_t frame = frameOf(shape, count);
      std::cout << "Total area: " << total_area << '\n'
                << "Overall frame rectangle: width = " << frame.width << ", height = " << frame.height << ", center = ("
                << frame.pos.x << ", " << frame.pos.y << ")\n";
    }
  }

  Rectangle makeRectangle()
  {
    return Rectangle({rectangle_center_x, rectangle_center_y}, rectangle_width, rectangle_height);
  }

  Square makeSquare()
  {
    return Square({square_center_x, square_center_y}, square_side);
  }

  Diamond makeDiamond()
  {
    return Diamond({diamond_center_x, diamond_center_y}, diamond_horizontal_diagonal, diamond_vertical_diagonal);
  }

  int runDemo(const ShapeAccess &shape, std::size_t count)
  {
    try
    {
      std::cout << std::fixed << std::setprecision(output_precision);
      std::cout << "Before scaling:\n";
      printAll(shape, count);

      point_t reference_point{};
      double factor = zero;

      std::cout << "Enter scaling point (x y) and positive factor: ";

      if (!(std::cin >> reference_point.x >> reference_point.y >> factor) || !std::isfinite(reference_point.x)
          || !std::isfinite(reference_point.y) || !std::isfinite(factor) || factor <= zero || !validLineEnd(std::cin))
      {
        std::cerr << "Error: invalid scaling parameters\n";
        return error_code;
      }

      for (std::size_t i = first_index; i < count; ++i)
      {
        scaleAroundPoint(shape(i), reference_point, factor);
      }

      std::cout << "After scaling:\n";
      printAll(shape, count);
    }
    catch (const std::exception &error)
    {
      std::cerr << "Error: " << error.what() << '\n';
      return error_code;
    }

    return success_code;
  }
}
