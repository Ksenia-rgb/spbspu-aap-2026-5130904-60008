#include "geometry.hpp"
#include <stdexcept>
namespace vitvickij
{
  namespace
  {
    constexpr double zero = 0.0;
    constexpr double one = 1.0;
    constexpr double two = 2.0;
  }
  void scaleAroundPoint(Shape &shape, const point_t &point, double factor)
  {
    const rectangle_t frame = shape.getFrameRect();

    const double dx = (factor - one) * (frame.pos.x - point.x);
    const double dy = (factor - one) * (frame.pos.y - point.y);

    shape.move(dx, dy);
    shape.scale(factor);
  }

  rectangle_t frameOf(const ConstShapeAccess &shape, std::size_t count)
  {
    if (count == 0)
    {
      throw std::logic_error("Empty composite has no frame");
    }
    double min_x = zero;
    double max_x = zero;
    double min_y = zero;
    double max_y = zero;

    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shape(i).getFrameRect();

      const double left = frame.pos.x - frame.width / two;
      const double right = frame.pos.x + frame.width / two;
      const double bottom = frame.pos.y - frame.height / two;
      const double top = frame.pos.y + frame.height / two;

      if (i == 0)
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

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
  }

}
