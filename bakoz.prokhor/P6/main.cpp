#include <cctype>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "poly-composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"

namespace bakoz
{
  rectangle_t getCompositeFrame(const CompositeShape& group)
  {
    if (group.empty())
    {
      throw std::invalid_argument("Cannot frame an empty collection");
    }
    constexpr double half_divisor = 2.0;
    const rectangle_t first_frame = group.get(0).getFrameRect();
    double left = first_frame.pos.x - (first_frame.width / half_divisor);
    double right = first_frame.pos.x + (first_frame.width / half_divisor);
    double bottom = first_frame.pos.y - (first_frame.height / half_divisor);
    double top = first_frame.pos.y + (first_frame.height / half_divisor);

    for (std::size_t i = 1; i < group.size(); ++i)
    {
      const rectangle_t frame = group.get(i).getFrameRect();
      const double cur_left = frame.pos.x - (frame.width / half_divisor);
      const double cur_right = frame.pos.x + (frame.width / half_divisor);
      const double cur_bottom = frame.pos.y - (frame.height / half_divisor);
      const double cur_top = frame.pos.y + (frame.height / half_divisor);

      if (cur_left < left)
      {
        left = cur_left;
      }
      if (cur_right > right)
      {
        right = cur_right;
      }
      if (cur_bottom < bottom)
      {
        bottom = cur_bottom;
      }
      if (cur_top > top)
      {
        top = cur_top;
      }
    }
    return rectangle_t{
        right - left, top - bottom, point_t{(left + right) / half_divisor, (bottom + top) / half_divisor}};
  }

  void scaleComposite(CompositeShape& group, point_t pivot, double k)
  {
    for (std::size_t i = 0; i < group.size(); ++i)
    {
      scaleAbout(group.get(i), pivot, k);
    }
  }

  void printComposite(const CompositeShape& group)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < group.size(); ++i)
    {
      const double area = group.get(i).getArea();
      total_area += area;
      std::cout << i + 1 << ": area=" << area << " frame=";
      printFrame(group.get(i).getFrameRect());
      std::cout << '\n';
    }
    std::cout << "TOTAL area=" << total_area << " frame=";
    printFrame(getCompositeFrame(group));
    std::cout << '\n';
  }
}

int main()
{
  try
  {
    constexpr double rect_width = 4.0;
    constexpr double rect_height = 2.0;
    constexpr double rect_x = 2.0;
    constexpr double rect_y = 1.0;

    constexpr double xquare_side = 2.0;
    constexpr double xquare_x = -2.0;
    constexpr double xquare_y = 3.0;

    constexpr double inner_side = 1.0;
    constexpr double inner_x = 0.0;
    constexpr double inner_y = 0.0;

    bakoz::CompositeShape scene;
    scene.append(new bakoz::Rectangle(rect_width, rect_height, bakoz::point_t{rect_x, rect_y}));
    scene.append(new bakoz::Xquare(xquare_side, bakoz::point_t{xquare_x, xquare_y}));

    bakoz::PolyCompositeShape* inner_poly = new bakoz::PolyCompositeShape();
    inner_poly->append(new bakoz::Xquare(inner_side, bakoz::point_t{inner_x, inner_y}));

    bakoz::PolyCompositeShape* outer_poly = new bakoz::PolyCompositeShape();
    outer_poly->append(new bakoz::Rectangle(xquare_side, inner_side, bakoz::point_t{rect_x, xquare_y}));
    outer_poly->append(inner_poly);
    scene.append(outer_poly);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "BEFORE\n";
    bakoz::printComposite(scene);

    bakoz::point_t pivot{0.0, 0.0};
    double k = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> k))
    {
      std::cerr << "ERROR: expected three numbers: x y k\n";
      return 1;
    }

    char tail = '\0';
    while (std::cin.get(tail) && tail != '\n')
    {
      if (!std::isspace(static_cast< unsigned char >(tail)))
      {
        throw std::invalid_argument("Unexpected characters after scale");
      }
    }

    bakoz::scaleComposite(scene, pivot, k);

    std::cout << "AFTER\n";
    bakoz::printComposite(scene);
  }
  catch (const std::exception& error)
  {
    std::cerr << "ERROR: " << error.what() << '\n';
    return 1;
  }
  return 0;
}

