#include <circle.hpp>

#include <stdexcept>

namespace kiriukhin {
  Circle::Circle(const point_t pos, const double radius):
    pos_(pos),
    radius_(radius)
  {
    if (radius_ <= 0) {
      throw std::invalid_argument("Circle radius must be positive");
    }
  }

  std::unique_ptr< Shape > Circle::clone() const
  {
    return std::make_unique< Circle >(*this);
  }

  double Circle::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return {radius_ + radius_, radius_ + radius_, pos_};
  }

  void Circle::move(const point_t p)
  {
    pos_ = p;
  }

  void Circle::move(const double dx, const double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Circle::scale(const double k)
  {
    if (k <= 0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    radius_ *= k;
  }
}
