#include <cmath>
#include <stdexcept>

#include "rectangle.hpp"
namespace kilyan
{
  Rectangle::Rectangle(double width, double height, const point_t& center):
    width_(width),
    height_(height),
    center_(center)
  {
    if (width <= 0.0 || height <= 0.0 || !std::isfinite(width) || !std::isfinite(height) || !std::isfinite(center.x)
        || !std::isfinite(center.y) || !std::isfinite(width * height))
    {
      throw std::invalid_argument("Invalid rectangle size");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t& pos)
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid position");
    }
    center_ = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    const double nx = center_.x + dx;
    const double ny = center_.y + dy;
    if (!std::isfinite(dx) || !std::isfinite(dy) || !std::isfinite(nx) || !std::isfinite(ny))
    {
      throw std::invalid_argument("Position overflow");
    }
    center_.x = nx;
    center_.y = ny;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    const double new_w = width_ * k;
    const double new_h = height_ * k;
    if (new_w <= 0.0 || new_h <= 0.0 || !std::isfinite(new_w) || !std::isfinite(new_h) || !std::isfinite(new_w * new_h))
    {
      throw std::invalid_argument("Rectangle scale ovrflow");
    }
    width_ = new_w;
    height_ = new_h;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
