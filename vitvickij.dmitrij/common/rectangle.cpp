#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

namespace vitvickij
{
  namespace
  {
    const double zero = 0.0;

    void validateDimension(double value)
    {
      if (!std::isfinite(value) || value <= zero)
      {
        throw std::invalid_argument("Rectangle dimensions must be positive and finite");
      }
    }

    void validateFactor(double factor)
    {
      if (!std::isfinite(factor) || factor <= zero)
      {
        throw std::invalid_argument("Scale factor must be positive and finite");
      }
    }
  }

  Rectangle::Rectangle(const point_t & center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    validateDimension(width_);
    validateDimension(height_);

    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Rectangle position must be finite");
    }
  }

  std::unique_ptr< Shape > Rectangle::clone() const
  {
    return std::make_unique< Rectangle >(*this);
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t & point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("New position must be finite");
    }

    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Move parameters must be finite");
    }

    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    validateFactor(factor);

    width_ *= factor;
    height_ *= factor;
  }
}
