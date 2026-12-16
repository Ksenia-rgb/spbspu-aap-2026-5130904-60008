#include "composite-shape.hpp"
#include "../common/base-types.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace kovalenko {
  constexpr double half = 0.5;

  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0) {
      return;
    }
    shapes_ = new Shape*[other.size_];
    capacity_ = other.size_;
    try {
      for (std::size_t i = 0; i < other.size_; ++i) {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    } catch (...) {
      for (std::size_t i = 0; i < size_; ++i) {
        delete shapes_[i];
      }
      delete[] shapes_;
      shapes_ = nullptr;
      size_ = 0;
      capacity_ = 0;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other) {
      CompositeShape tmp(other);
      swap(tmp);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other) {
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void CompositeShape::checkIndex(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape: index out of range");
    }
  }

  void CompositeShape::reallocate(std::size_t new_cap)
  {
    Shape** const new_shapes = new_cap == 0 ? nullptr : new Shape*[new_cap];
    for (std::size_t i = 0; i < size_; ++i) {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_cap;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    if (shape == nullptr) {
      throw std::invalid_argument("CompositeShape: cannot add null shape");
    }
    if (size_ == capacity_) {
      reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    for (std::size_t i = size_; i > 0; --i) {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[0] = shape;
    ++size_;
  }

  void CompositeShape::append(Shape* shape)
  {
    if (shape == nullptr) {
      throw std::invalid_argument("CompositeShape: cannot add null shape");
    }
    if (size_ == capacity_) {
      reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    shapes_[size_] = shape;
    ++size_;
  }

  void CompositeShape::add(std::size_t pos, Shape* shape)
  {
    if (shape == nullptr) {
      throw std::invalid_argument("CompositeShape: cannot add null shape");
    }
    if (pos > size_) {
      throw std::out_of_range("CompositeShape: position out of range");
    }
    if (size_ == capacity_) {
      reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    for (std::size_t i = size_; i > pos; --i) {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[pos] = shape;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    checkIndex(index);
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    checkIndex(index);
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    checkIndex(index);
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (size_ == 0) {
      return;
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0) {
      return;
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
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

  void CompositeShape::reserve(std::size_t new_cap)
  {
    if (new_cap > capacity_) {
      reallocate(new_cap);
    }
  }

  void CompositeShape::shrink()
  {
    if (capacity_ > size_) {
      reallocate(size_);
    }
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
      total += shapes_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0) {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t const first_rect = shapes_[0]->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width * half;
    double max_x = first_rect.pos.x + first_rect.width * half;
    double min_y = first_rect.pos.y - first_rect.height * half;
    double max_y = first_rect.pos.y + first_rect.height * half;

    for (std::size_t i = 1; i < size_; ++i) {
      rectangle_t const rect = shapes_[i]->getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width * half);
      max_x = std::max(max_x, rect.pos.x + rect.width * half);
      min_y = std::min(min_y, rect.pos.y - rect.height * half);
      max_y = std::max(max_y, rect.pos.y + rect.height * half);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
  }

  void CompositeShape::move(const point_t& pos)
  {
    rectangle_t const rect = getFrameRect();
    move(pos.x - rect.pos.x, pos.y - rect.pos.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i) {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rectangle_t const rect = getFrameRect();
    point_t const pivot = rect.pos;

    for (std::size_t i = 0; i < size_; ++i) {
      rectangle_t const shape_rect = shapes_[i]->getFrameRect();
      point_t const new_center{pivot.x + k * (shape_rect.pos.x - pivot.x), pivot.y + k * (shape_rect.pos.y - pivot.y)};
      shapes_[i]->scale(k);
      shapes_[i]->move(new_center);
    }
  }

}
