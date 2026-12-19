#ifndef SHAPE_OPERATIONS_HPP
#define SHAPE_OPERATIONS_HPP

#include <shape.hpp>

namespace kiriukhin {
  rectangle_t mergeFrames(rectangle_t first, rectangle_t second);
  void scaleAbout(Shape & shape, point_t center, double factor);
}

#endif
