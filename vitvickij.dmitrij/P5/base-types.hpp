#ifndef DMITRIJ_BASE_TYPES_HPP
#define DMITRIJ_BASE_TYPES_HPP

namespace dmitrij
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
}

#endif
