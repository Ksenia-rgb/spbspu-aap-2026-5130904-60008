#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace vitvickij
{
  CompositeShape::CompositeShape(const CompositeShape& other):
    items_(std::make_unique< Item[] >(other.count_)),
    count_(other.count_)
  {
    for (std::size_t i = 0; i < count_; ++i)
    {
      items_[i] = other.get(i).clone();
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept
  {
    swap(other);
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    items_.swap(other.items_);
    std::swap(count_, other.count_);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    CompositeShape moved(std::move(other));
    swap(moved);
    return *this;
  }

  std::unique_ptr< Shape > CompositeShape::clone() const
  {
    return std::make_unique< CompositeShape >(*this);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > count_)
    {
      throw std::out_of_range("Invalid insertion position");
    }
    auto next = std::make_unique< Item[] >(count_ + 1);
    next[index] = shape.clone();
    for (std::size_t i = 0; i < count_; ++i)
    {
      next[i < index ? i : i + 1] = std::move(items_[i]);
    }
    items_ = std::move(next);
    ++count_;
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(count_, shape);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  bool CompositeShape::remove(std::size_t index) noexcept
  {
    if (index >= count_)
    {
      return false;
    }
    for (std::size_t i = index + 1; i < count_; ++i)
    {
      items_[i - 1] = std::move(items_[i]);
    }
    items_[--count_].reset();
    return true;
  }

  bool CompositeShape::dropFirst() noexcept
  {
    return remove(0);
  }

  bool CompositeShape::dropLast() noexcept
  {
    return !empty() && remove(count_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    items_.reset();
    count_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return count_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return count_ == 0;
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *items_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *items_[index];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= count_)
    {
      throw std::out_of_range("Shape index out of range");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= count_)
    {
      throw std::out_of_range("Shape index out of range");
    }
    return get(index);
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
    return at(empty() ? 0 : count_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(empty() ? 0 : count_ - 1);
  }
}
