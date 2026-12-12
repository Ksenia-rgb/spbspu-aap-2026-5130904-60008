#include "polymorphic-composite.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include "../common/base-types.hpp"
#include "../common/shape-utils.hpp"

namespace tirkacheva
{
  const std::string inv_coords = "Invalid coordinates";
  const std::string inv_scale_fac = "Invalid scale factor";

  double PolyComposite::getArea() const
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size(); ++i)
    {
      area += get(i).getArea();
    }
    return area;
  }

  rectangle_t PolyComposite::getFrameRect() const
  {
    if (empty())
    {
      return rectangle_t{0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t frame = get(0).getFrameRect();
    for (std::size_t i = 1; i < size(); ++i)
    {
      frame = unionFrame(frame, get(i).getFrameRect());
    }
    return frame;
  }

  void PolyComposite::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(inv_coords);
    }
    for (std::size_t i = 0; i < size(); ++i)
    {
      get(i).move(dx, dy);
    }
  }

  void PolyComposite::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(inv_coords);
    }
    const point_t old_center = getFrameRect().pos;
    move(center.x - old_center.x, center.y - old_center.y);
  }

  void PolyComposite::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(inv_scale_fac);
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size(); ++i)
    {
      scaleFromPoint(get(i), center, k);
    }
  }

  PolyComposite* PolyComposite::clone() const
  {
    return new PolyComposite(*this);
  }
}
