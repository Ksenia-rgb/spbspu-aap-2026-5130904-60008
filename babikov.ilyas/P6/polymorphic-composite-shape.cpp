#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

#include "polymorphic-composite-shape.hpp"

namespace babikov
{
  namespace
  {
    const std::string EMPTY_SHAPE_ERR = "PolymorphicCompositeShape is empty";
    const std::string OVERFLOW_ERR = "Coordinate overflow in composite shape";
    constexpr double HALF_DIV = 2.0;
  }

  PolymorphicCompositeShape::PolymorphicCompositeShape(const PolymorphicCompositeShape& other):
    CompositeShape(other),
    Shape(other)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(PolymorphicCompositeShape&& other) noexcept:
    CompositeShape(std::move(other)),
    Shape(std::move(other))
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(const CompositeShape& other):
    CompositeShape(other)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(CompositeShape&& other) noexcept:
    CompositeShape(std::move(other))
  {}

  Shape* PolymorphicCompositeShape::clone() const
  {
    return new PolymorphicCompositeShape(*this);
  }

  double PolymorphicCompositeShape::doGetArea() const
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < size(); ++i)
    {
      total_area += get(i)->getArea();
    }

    return total_area;
  }

  rectangle_t PolymorphicCompositeShape::doGetFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error(EMPTY_SHAPE_ERR);
    }

    const rectangle_t first_rect = get(0)->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width / HALF_DIV;
    double max_x = first_rect.pos.x + first_rect.width / HALF_DIV;
    double min_y = first_rect.pos.y - first_rect.height / HALF_DIV;
    double max_y = first_rect.pos.y + first_rect.height / HALF_DIV;

    for (std::size_t i = 1; i < size(); ++i)
    {
      const rectangle_t rect = get(i)->getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width / HALF_DIV);
      max_x = std::max(max_x, rect.pos.x + rect.width / HALF_DIV);
      min_y = std::min(min_y, rect.pos.y - rect.height / HALF_DIV);
      max_y = std::max(max_y, rect.pos.y + rect.height / HALF_DIV);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t center = {min_x + width / HALF_DIV, min_y + height / HALF_DIV};

    if (!std::isfinite(width) || !std::isfinite(height))
    {
      throw std::overflow_error(OVERFLOW_ERR);
    }

    return {width, height, center};
  }

  void PolymorphicCompositeShape::doMove(const point_t& position)
  {
    if (empty())
    {
      return;
    }

    const point_t current_center = getFrameRect().pos;
    const double dx = position.x - current_center.x;
    const double dy = position.y - current_center.y;

    doMove(dx, dy);
  }

  void PolymorphicCompositeShape::doMove(double dx, double dy)
  {
    for (std::size_t i = 0; i < size(); ++i)
    {
      get(i)->move(dx, dy);
    }
  }

  void PolymorphicCompositeShape::doScale(double coefficient)
  {
    if (empty())
    {
      return;
    }

    const point_t center = getFrameRect().pos;

    for (std::size_t i = 0; i < size(); ++i)
    {
      Shape* item = get(i);
      const point_t item_pos = item->getFrameRect().pos;
      const double dx = (item_pos.x - center.x) * (coefficient - 1.0);
      const double dy = (item_pos.y - center.y) * (coefficient - 1.0);

      item->move(dx, dy);
      item->scale(coefficient);
    }
  }
}
