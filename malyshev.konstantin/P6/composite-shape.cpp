#include "composite-shape.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace malyshev
{
  constexpr double divisor_two = 2.0;

  CompositeShape::CompositeShape() noexcept:
    array_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    array_(nullptr),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    if (capacity_ > 0)
    {
      array_ = new Shape *[capacity_];
      for (std::size_t i = 0; i < size_; ++i)
      {
        array_[i] = other.array_[i]->clone();
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    array_(other.array_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.array_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] array_;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      
      Shape **swap_array = array_;
      array_ = temp.array_;
      temp.array_ = swap_array;

      const std::size_t swap_size = size_;
      size_ = temp.size_;
      temp.size_ = swap_size;

      const std::size_t swap_capacity = capacity_;
      capacity_ = temp.capacity_;
      temp.capacity_ = swap_capacity;
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] array_;

      array_ = other.array_;
      size_ = other.size_;
      capacity_ = other.capacity_;

      other.array_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  double CompositeShape::getArea() const
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total_area += array_[i]->getArea();
    }
    return total_area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first_rect = array_[0]->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width / divisor_two;
    double max_x = first_rect.pos.x + first_rect.width / divisor_two;
    double min_y = first_rect.pos.y - first_rect.height / divisor_two;
    double max_y = first_rect.pos.y + first_rect.height / divisor_two;

    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t r = array_[i]->getFrameRect();
      min_x = std::min(min_x, r.pos.x - r.width / divisor_two);
      max_x = std::max(max_x, r.pos.x + r.width / divisor_two);
      min_y = std::min(min_y, r.pos.y - r.height / divisor_two);
      max_y = std::max(max_y, r.pos.y + r.height / divisor_two);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / divisor_two, (min_y + max_y) / divisor_two}};
  }

  void CompositeShape::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const point_t center = getFrameRect().pos;
    move(position.x - center.x, position.y - center.y);
  }

  void CompositeShape::move(double dx, double dy) // NOLINT(readability-make-member-function-const)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Offsets must be finite");
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      array_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k) // NOLINT(readability-make-member-function-const)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale must be positive and finite");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t shape_center = array_[i]->getFrameRect().pos;
      array_[i]->move((shape_center.x - center.x) * (k - 1.0), (shape_center.y - center.y) * (k - 1.0));
      array_[i]->scale(k);
    }
  }

  Shape *CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::ensureCapacity()
  {
    if (size_ >= capacity_)
    {
      constexpr std::size_t initial_cap = 4;
      constexpr std::size_t cap_multiplier = 2;
      reserve(capacity_ == 0 ? initial_cap : capacity_ * cap_multiplier);
    }
  }

  void CompositeShape::preappend(const Shape *shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape *shape)
  {
    if (!shape)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    ensureCapacity();
    array_[size_++] = shape->clone();
  }

  void CompositeShape::add(std::size_t index, const Shape *shape)
  {
    if (!shape)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    if (index > size_)
    {
      throw std::out_of_range("Index out of bounds");
    }
    ensureCapacity();
    for (std::size_t i = size_; i > index; --i)
    {
      array_[i] = array_[i - 1];
    }
    array_[index] = shape->clone();
    size_++;
  }

  Shape &CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::at(std::size_t index) // NOLINT(readability-make-member-function-const)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of bounds");
    }
    return *array_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of bounds");
    }
    return *array_[index];
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return *array_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *array_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of bounds for removal");
    }
    delete array_[index];
    for (std::size_t i = index; i < size_ - 1; ++i)
    {
      array_[i] = array_[i + 1];
    }
    size_--;
  }

  void CompositeShape::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete array_[i];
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

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape **new_array = new Shape *[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_array[i] = array_[i];
    }
    delete[] array_;
    array_ = new_array;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    if (size_ == 0)
    {
      delete[] array_;
      array_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape **new_array = new Shape *[size_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_array[i] = array_[i];
    }
    delete[] array_;
    array_ = new_array;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
}

