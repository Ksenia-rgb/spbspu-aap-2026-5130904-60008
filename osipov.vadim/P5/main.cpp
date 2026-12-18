#include <iostream>
#include <limits>
#include "xquare.hpp"
#include "rectangle.hpp"

void printShapes(shapes::Shape* shapes[], int count)
{
  for (int i = 0; i < count; ++i)
  {
    const shapes::rectangle_t frame = shapes[i]->getFrameRect();
    std::cout << "Shape " << (i + 1) << ":\n";
    std::cout << "  Area: " << shapes[i]->getArea() << "\n";
    std::cout << "  Frame: width=" << frame.width << ", height=" << frame.height << ", center=(" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }
}

void printOverallInfo(shapes::Shape* shapes[], int count)
{
  const double half_divisor = 2.0;
  double total_area = 0.0;
  double min_x = std::numeric_limits< double >::max();
  double max_x = std::numeric_limits< double >::lowest();
  double min_y = std::numeric_limits< double >::max();
  double max_y = std::numeric_limits< double >::lowest();

  for (int i = 0; i < count; ++i)
  {
    total_area += shapes[i]->getArea();
    const shapes::rectangle_t frame = shapes[i]->getFrameRect();

    const double left = frame.pos.x - (frame.width / half_divisor);
    const double right = frame.pos.x + (frame.width / half_divisor);
    const double bottom = frame.pos.y - (frame.height / half_divisor);
    const double top = frame.pos.y + (frame.height / half_divisor);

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
  std::cout << "Overall total area: " << total_area << "\n";
  std::cout << "Overall frame: width=" << (max_x - min_x) << ", height=" << (max_y - min_y) << ", center=("
            << ((max_x + min_x) / half_divisor) << ", " << ((max_y + min_y) / half_divisor) << ")\n\n";
}

void scaleShapes(shapes::Shape* shapes[], int count, const shapes::point_t& center, double coefficient)
{
  for (int i = 0; i < count; ++i)
  {
    const shapes::point_t pos = shapes[i]->getFrameRect().pos;
    const double new_x = center.x + ((pos.x - center.x) * coefficient);
    const double new_y = center.y + ((pos.y - center.y) * coefficient);
    const shapes::point_t new_pos = {new_x, new_y};

    shapes[i]->move(new_pos);
    shapes[i]->scale(coefficient);
  }
}

void cleanup(shapes::Shape* shapes[], int count)
{
  for (int i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
}

int main()
{
  const int shape_count = 3;
  shapes::Shape* shapes[shape_count];

  const double xquare_side_1 = 10.0;
  const double xquare_pos_1_x = 0.0;
  const double xquare_pos_1_y = 0.0;
  const double xquare_side_2 = 4.0;
  const double xquare_pos_2_x = 5.0;
  const double xquare_pos_2_y = 5.0;
  const double rect_width = 8.0;
  const double rect_height = 6.0;
  const double rect_pos_x = 2.0;
  const double rect_pos_y = 2.0;

  try
  {
    shapes[0] = new shapes::Xquare(xquare_side_1, {xquare_pos_1_x, xquare_pos_1_y});
    shapes[1] = new shapes::Xquare(xquare_side_2, {xquare_pos_2_x, xquare_pos_2_y});
    shapes[2] = new shapes::Rectangle(rect_width, rect_height, {rect_pos_x, rect_pos_y});
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error creating shapes: " << e.what() << "\n";
    return 1;
  }

  std::cout << "--- Before scaling ---\n";
  printShapes(shapes, shape_count);
  printOverallInfo(shapes, shape_count);

  shapes::point_t center = {0.0, 0.0};
  double coefficient = 0.0;

  std::cout << "Enter scaling center (x y): ";
  if (!(std::cin >> center.x >> center.y))
  {
    std::cerr << "Invalid center input\n";
    cleanup(shapes, shape_count);
    return 1;
  }

  std::cout << "Enter scaling coefficient: ";
  if (!(std::cin >> coefficient) || coefficient <= 0.0)
  {
    std::cerr << "Invalid coefficient\n";
    cleanup(shapes, shape_count);
    return 1;
  }

  scaleShapes(shapes, shape_count, center, coefficient);

  std::cout << "\n--- After scaling ---\n";
  printShapes(shapes, shape_count);
  printOverallInfo(shapes, shape_count);

  cleanup(shapes, shape_count);
  return 0;
}
