#ifndef SAVENKO_BASE_TYPES_HPP
#define SAVENKO_BASE_TYPES_HPP

namespace savenko {
  struct point_t {
    double x;
    double y;
  };

  struct rectangle_t {
    double width;
    double height;
    point_t pos;
  };
}

#endif
