#include <rectangle.hpp>

#include <stdexcept>

namespace kiriukhin {
  Rectangle::Rectangle(const point_t pos, const double width, const double height):
    pos_(pos),
    width_(width),
    height_(height)
  {
    if (width_ <= 0 || height_ <= 0) {
      throw std::invalid_argument("Rectangle sides must be positive");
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
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t p)
  {
    pos_ = p;
  }

  void Rectangle::move(const double dx, const double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(const double k)
  {
    if (k <= 0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }
}
