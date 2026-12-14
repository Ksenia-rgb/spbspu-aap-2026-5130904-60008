#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <cmath>
#include <cstdlib>
#include <string>
#include <sstream>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "composite-shape.hpp"

namespace koshutin
{
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double circle_radius = 3.0;
  constexpr double bubble_radius = 5.0;
  
  const point_t rectangle_pos = {1.0, 1.0};
  const point_t circle_pos = {-2.0, 4.0};
  const point_t bubble_circle_pos = {0.0, 0.0};
  const point_t bubble_pos = {1.0, 1.0};
  
  void scaleComposite(CompositeShape &, point_t, double);
  void printFrame(const Shape &);
  void printCompositeInfo(const CompositeShape &);
}

int main()
{
  try
  {
    koshutin::Rectangle rectangle(koshutin::rectangle_width, koshutin::rectangle_height, koshutin::rectangle_pos);
    koshutin::Circle circle(koshutin::circle_radius, koshutin::circle_pos);
    koshutin::Bubble bubble(koshutin::bubble_radius, koshutin::bubble_circle_pos, koshutin::bubble_pos);
    
    koshutin::CompositeShape composite;
    composite.append(rectangle);
    composite.append(circle);
    composite.append(bubble);
    
    std::cout << "Before: " << "\n";
    koshutin::printCompositeInfo(composite);
    
    std::string line;
    if (!std::getline(std::cin, line))
    {
      throw std::invalid_argument("Invalid input");
    }
    
    std::istringstream iss(line);
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    
    if (!(iss >> x >> y >> k) || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k) || !((iss >> std::ws).eof()))
    {
      throw std::invalid_argument("Invalid input");
    }
    
    koshutin::scaleComposite(composite, {x,y}, k);
    
    std::cout << "After:" << "\n";
    koshutin::printCompositeInfo(composite);
  }
  catch (const std::exception &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }
  
  return 0;
}

namespace koshutin
{
  void scaleComposite(CompositeShape &composite, point_t point, double k)
  {
    if (composite.empty())
    {
      return;
    }
    const rectangle_t before = composite.getFrameRect();
    composite.move(point);
    const rectangle_t at_target = composite.getFrameRect();
    const double dx = before.pos.x - at_target.pos.x;
    const double dy = before.pos.y - at_target.pos.y;
    
    composite.scale(k);
    composite.move(dx * k, dy * k);
  }

  void printFrame(const Shape &shape)
  {
    const rectangle_t frame = shape.getFrameRect();
    
    std::cout << "width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", pos_x = " << frame.pos.x;
    std::cout << ", pos_y = " << frame.pos.y << "\n";
  }
  
  void printCompositeInfo(const CompositeShape &composite)
  {
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << (i+1) << " area = " << composite.get(i).getArea() << "\n";
    }
    std::cout << "Total area = " << composite.getArea() << "\n";
    
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << (i + 1) << " frame: ";
      printFrame(composite.get(i));
    }
  
    std::cout << "Total frame: ";
    printFrame(composite);
  }
}
