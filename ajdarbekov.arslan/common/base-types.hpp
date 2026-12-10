#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace ajdarbekov
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };

  struct circle_t
  {
    double radius;
    point_t pos;
  };

  struct bubble_t
  {
    double radius;
    point_t pos;
    point_t center_of_circle;
  };
}

#endif
