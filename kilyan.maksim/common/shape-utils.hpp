#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP
#include "base-types.hpp"
#include "shape.hpp"
namespace kilyan
{
  struct frame_bounds_t
  {
    point_t ref;
    double min_dx;
    double max_dx;
    double min_dy;
    double max_dy;
  };

  bool isFrameRepresentable(const rectangle_t& frame);
  void scaleAroundPoint(Shape& shape, const point_t& origin, double k);
  frame_bounds_t initFrameBounds(const rectangle_t& first);
  void includeFrameBounds(frame_bounds_t& bounds, const rectangle_t& frame);
  rectangle_t finalizeFrameBounds(const frame_bounds_t& bounds);
  void accumulateShapeArea(const Shape& shape, double& total_area);
  void printFrame(const rectangle_t& frame);
  void printShapeLine(const Shape& shape);
  bool readScaleParams(point_t& origin, double& k);
}
#endif
