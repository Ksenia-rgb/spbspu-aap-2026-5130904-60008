#ifndef RECTANGLE_CPP
#define RECTANGLE_CPP

#include "rectangle.hpp"

#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"

hedeya::Rectangle::Rectangle(const point_t& position, double width, double height):
  center_(position),
  width_(width),
  height_(height)
{
  if (width <= 0.0)
  {
    throw std::invalid_argument("Rectangle width must be positive");
  }
  if (height <= 0.0)
  {
    throw std::invalid_argument("Rectangle height must be positive");
  }
}

double hedeya::Rectangle::getArea() const
{
  return width_ * height_;
}

hedeya::rectangle_t hedeya::Rectangle::getFrameRect() const
{
  return rectangle_t{width_, height_, center_};
}

void hedeya::Rectangle::move(const point_t& position)
{
  center_ = position;
}

void hedeya::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void hedeya::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Rectangle scale factor must be positive");
  }
  width_ *= factor;
  height_ *= factor;
}

hedeya::Shape* hedeya::Rectangle::clone() const
{
  return new Rectangle(*this);
}

#endif
