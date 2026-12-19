#include "composite-shape.hpp"

#include <limits>
#include <stdexcept>
#include <utility>
#include <shape-operations.hpp>

namespace kiriukhin {
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape & other):
    shapes_(other.empty() ? nullptr : std::make_unique< ShapePtr[] >(other.size_)),
    size_(other.size_)
  {
    for (std::size_t i = 0; i < size_; ++i) {
      shapes_[i] = other.get(i).clone();
    }
  }

  CompositeShape::CompositeShape(CompositeShape && other) noexcept:
    shapes_(std::move(other.shapes_)),
    size_(std::exchange(other.size_, 0))
  {}

  CompositeShape & CompositeShape::operator=(const CompositeShape & other)
  {
    if (this != &other) {
      CompositeShape copy(other);
      *this = std::move(copy);
    }
    return *this;
  }

  CompositeShape & CompositeShape::operator=(CompositeShape && other) noexcept
  {
    if (this != &other) {
      shapes_ = std::move(other.shapes_);
      size_ = std::exchange(other.size_, 0);
    }
    return *this;
  }

  std::unique_ptr< Shape > CompositeShape::clone() const
  {
    return std::make_unique< CompositeShape >(*this);
  }

  double CompositeShape::getArea() const
  {
    double sum = 0;
    for (std::size_t i = 0; i < size_; ++i) {
      sum += get(i).getArea();
    }
    return sum;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty()) {
      return {0, 0, {0, 0}};
    }
    rectangle_t frame = first().getFrameRect();
    for (std::size_t i = 1; i < size_; ++i) {
      frame = mergeFrames(frame, get(i).getFrameRect());
    }
    return frame;
  }

  void CompositeShape::move(const point_t pos)
  {
    const point_t center = getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }

  void CompositeShape::move(const double dx, const double dy)
  {
    for (std::size_t i = 0; i < size_; ++i) {
      get(i).move(dx, dy);
    }
  }

  void CompositeShape::scale(const double factor)
  {
    if (factor <= 0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i) {
      scaleAbout(get(i), center, factor);
    }
  }

  void CompositeShape::preappend(const Shape & shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape & shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(const std::size_t index, const Shape & shape)
  {
    if (index > size_) {
      throw std::out_of_range("CompositeShape insertion index out of range");
    }
    if (size_ == std::numeric_limits< std::size_t >::max()) {
      throw std::length_error("CompositeShape is too large");
    }
    ShapePtr copy = shape.clone();
    auto expanded = std::make_unique< ShapePtr[] >(size_ + 1);
    for (std::size_t i = 0; i < index; ++i) {
      expanded[i] = std::move(shapes_[i]);
    }
    expanded[index] = std::move(copy);
    for (std::size_t i = index; i < size_; ++i) {
      expanded[i + 1] = std::move(shapes_[i]);
    }
    shapes_ = std::move(expanded);
    ++size_;
  }

  Shape & CompositeShape::first()
  {
    return at(0);
  }

  const Shape & CompositeShape::first() const
  {
    return at(0);
  }

  Shape & CompositeShape::last()
  {
    checkIndex(0);
    return get(size_ - 1);
  }

  const Shape & CompositeShape::last() const
  {
    checkIndex(0);
    return get(size_ - 1);
  }

  Shape & CompositeShape::at(const std::size_t index)
  {
    checkIndex(index);
    return get(index);
  }

  const Shape & CompositeShape::at(const std::size_t index) const
  {
    checkIndex(index);
    return get(index);
  }

  Shape & CompositeShape::get(const std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape & CompositeShape::get(const std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(const std::size_t index)
  {
    checkIndex(index);
    erase(index);
  }

  void CompositeShape::dropFirst() noexcept
  {
    if (!empty()) {
      erase(0);
    }
  }

  void CompositeShape::dropLast() noexcept
  {
    if (!empty()) {
      erase(size_ - 1);
    }
  }

  void CompositeShape::clear() noexcept
  {
    shapes_.reset();
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::checkIndex(const std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape index out of range");
    }
  }

  void CompositeShape::erase(const std::size_t index) noexcept
  {
    for (std::size_t i = index; i < size_ - 1; ++i) {
      shapes_[i] = std::move(shapes_[i + 1]);
    }
    shapes_[--size_].reset();
    if (empty()) {
      shapes_.reset();
    }
  }
}
