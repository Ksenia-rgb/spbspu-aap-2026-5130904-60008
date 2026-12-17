#ifndef TRIANGLE_CPP
#define TRIANGLE_CPP

#include "triangle.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"

namespace hedeya
{
  namespace
  {
    constexpr double HALF = 0.5;
    constexpr double VERTEX_COUNT = 3.0;
  }
}

hedeya::Triangle::Triangle(const point_t& first, const point_t& second, const point_t& third):
  vertices_{first, second, third},
  center_{(first.x + second.x + third.x) / VERTEX_COUNT, (first.y + second.y + third.y) / VERTEX_COUNT}
{
  const double double_area = (second.x - first.x) * (third.y - first.y) - (second.y - first.y) * (third.x - first.x);
  if (double_area == 0.0)
  {
    throw std::invalid_argument("Triangle vertices must not be collinear");
  }
}

double hedeya::Triangle::getArea() const
{
  const double double_area = (vertices_[1].x - vertices_[0].x) * (vertices_[2].y - vertices_[0].y)
      - (vertices_[1].y - vertices_[0].y) * (vertices_[2].x - vertices_[0].x);
  return std::abs(double_area) * HALF;
}

hedeya::rectangle_t hedeya::Triangle::getFrameRect() const
{
  const double min_x = std::min(vertices_[0].x, std::min(vertices_[1].x, vertices_[2].x));
  const double max_x = std::max(vertices_[0].x, std::max(vertices_[1].x, vertices_[2].x));
  const double min_y = std::min(vertices_[0].y, std::min(vertices_[1].y, vertices_[2].y));
  const double max_y = std::max(vertices_[0].y, std::max(vertices_[1].y, vertices_[2].y));

  const point_t center{(min_x + max_x) * HALF, (min_y + max_y) * HALF};
  return rectangle_t{max_x - min_x, max_y - min_y, center};
}

void hedeya::Triangle::move(const point_t& position)
{
  move(position.x - center_.x, position.y - center_.y);
}

void hedeya::Triangle::move(double dx, double dy)
{
  for (std::size_t i = 0; i < 3; ++i)
  {
    vertices_[i].x += dx;
    vertices_[i].y += dy;
  }
  center_.x += dx;
  center_.y += dy;
}

void hedeya::Triangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Triangle scale factor must be positive");
  }
  for (std::size_t i = 0; i < 3; ++i)
  {
    vertices_[i].x = center_.x + (vertices_[i].x - center_.x) * factor;
    vertices_[i].y = center_.y + (vertices_[i].y - center_.y) * factor;
  }
}

hedeya::Shape* hedeya::Triangle::clone() const
{
  return new Triangle(*this);
}

#endif
