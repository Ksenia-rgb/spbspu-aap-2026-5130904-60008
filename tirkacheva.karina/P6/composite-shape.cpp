#include "composite-shape.hpp"
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include "../common/shape.hpp"

namespace tirkacheva
{
  const std::string inv_index = "Invalid shape index";
  const std::string no_shapes = "Composite shape is empty";
  constexpr std::size_t growth_factor = 2;

  namespace
  {
    Shape** allocate(std::size_t count)
    {
      return count == 0 ? nullptr : new Shape*[count];
    }
  }

  CompositeShape::CompositeShape():
    data_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    data_(allocate(other.size_)),
    size_(0),
    capacity_(other.size_)
  {
    try
    {
      for (; size_ < other.size_; ++size_)
      {
        data_[size_] = other.data_[size_]->clone();
      }
    }
    catch (...)
    {
      destroy();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    data_(other.data_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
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

  CompositeShape::~CompositeShape()
  {
    destroy();
  }

  void CompositeShape::add(std::size_t pos, const Shape& shape)
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    std::unique_ptr< Shape > copy(shape.clone());
    if (size_ == capacity_)
    {
      reserve(capacity_ == 0 ? 1 : capacity_ * growth_factor);
    }
    for (std::size_t i = size_; i > pos; --i)
    {
      data_[i] = data_[i - 1];
    }
    data_[pos] = copy.release();
    ++size_;
  }

  void CompositeShape::add(std::size_t pos, const CompositeShape& other)
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    CompositeShape copy(other);
    splice(pos, copy);
  }

  void CompositeShape::add(std::size_t pos, CompositeShape&& other)
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    if (this != &other)
    {
      splice(pos, other);
    }
  }

  CompositeShape CompositeShape::add(std::size_t pos, const Shape& shape) const
  {
    CompositeShape result(*this);
    result.add(pos, shape);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t pos, const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.add(pos, other);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t pos, CompositeShape&& other) const
  {
    CompositeShape result(*this);
    if (this == &other)
    {
      result.add(pos, *this);
    }
    else
    {
      result.add(pos, std::move(other));
    }
    return result;
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    add(size_, other);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    add(size_, std::move(other));
  }

  CompositeShape CompositeShape::append(const Shape& shape) const
  {
    return add(size_, shape);
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    return add(size_, other);
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    return add(size_, std::move(other));
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    add(0, other);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    add(0, std::move(other));
  }

  CompositeShape CompositeShape::preappend(const Shape& shape) const
  {
    return add(0, shape);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    return add(0, other);
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    return add(0, std::move(other));
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, const Shape& shape)
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    if (contains(&shape))
    {
      return 1;
    }
    add(pos, shape);
    return 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, const CompositeShape& other)
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    CompositeShape fresh;
    fresh.reserve(other.size_);
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (contains(other.data_[i]))
      {
        ++duplicates;
      }
      else
      {
        fresh.append(*other.data_[i]);
      }
    }
    splice(pos, fresh);
    return duplicates;
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, CompositeShape&& other)
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    if (this == &other)
    {
      return size_;
    }
    splice(pos, other);
    return 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, const Shape& shape) const
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    return contains(&shape) ? 1 : 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, const CompositeShape& other) const
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    return countCommon(other);
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, CompositeShape&& other) const
  {
    if (pos > size_)
    {
      throw std::out_of_range(inv_index);
    }
    return countCommon(other);
  }

  std::size_t CompositeShape::merge(const Shape& shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeAt(size_, other);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    return mergeAt(size_, std::move(other));
  }

  std::size_t CompositeShape::merge(const Shape& shape) const
  {
    return mergeAt(size_, shape);
  }

  std::size_t CompositeShape::merge(const CompositeShape& other) const
  {
    return mergeAt(size_, other);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other) const
  {
    return mergeAt(size_, std::move(other));
  }

  std::size_t CompositeShape::premerge(const Shape& shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeAt(0, other);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return mergeAt(0, std::move(other));
  }

  std::size_t CompositeShape::premerge(const Shape& shape) const
  {
    return mergeAt(0, shape);
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other) const
  {
    return mergeAt(0, other);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other) const
  {
    return mergeAt(0, std::move(other));
  }

  std::size_t CompositeShape::merge()
  {
    return removeDuplicates();
  }

  std::size_t CompositeShape::merge() const
  {
    return countDuplicates();
  }

  std::size_t CompositeShape::premerge()
  {
    return removeDuplicates();
  }

  std::size_t CompositeShape::premerge() const
  {
    return countDuplicates();
  }

  std::size_t CompositeShape::mergeAt()
  {
    return removeDuplicates();
  }

  std::size_t CompositeShape::mergeAt() const
  {
    return countDuplicates();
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
    if (empty())
    {
      throw std::out_of_range(no_shapes);
    }
    return *data_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range(no_shapes);
    }
    return *data_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(inv_index);
    }
    return *data_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(inv_index);
    }
    return *data_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *data_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *data_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(inv_index);
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      data_[i] = data_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range(no_shapes);
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range(no_shapes);
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete data_[i];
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
    Shape** const new_data = allocate(new_capacity);
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_)
    {
      return;
    }
    Shape** const new_data = allocate(size_);
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void CompositeShape::destroy() noexcept
  {
    clear();
    delete[] data_;
    data_ = nullptr;
    capacity_ = 0;
  }

  void CompositeShape::splice(std::size_t pos, CompositeShape& other)
  {
    const std::size_t count = other.size_;
    reserve(size_ + count);
    for (std::size_t i = size_; i > pos; --i)
    {
      data_[i + count - 1] = data_[i - 1];
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      data_[pos + i] = other.data_[i];
    }
    size_ += count;
    other.size_ = 0;
  }

  bool CompositeShape::contains(const Shape* shape) const noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (data_[i] == shape)
      {
        return true;
      }
    }
    return false;
  }

  std::size_t CompositeShape::countCommon(const CompositeShape& other) const noexcept
  {
    std::size_t common = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (contains(other.data_[i]))
      {
        ++common;
      }
    }
    return common;
  }

  std::size_t CompositeShape::removeDuplicates() noexcept
  {
    std::size_t kept = 0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      bool seen = false;
      for (std::size_t j = 0; j < kept && !seen; ++j)
      {
        seen = (data_[j] == data_[i]);
      }
      if (!seen)
      {
        data_[kept++] = data_[i];
      }
    }
    const std::size_t removed = size_ - kept;
    size_ = kept;
    return removed;
  }

  std::size_t CompositeShape::countDuplicates() const noexcept
  {
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      bool seen = false;
      for (std::size_t j = 0; j < i && !seen; ++j)
      {
        seen = (data_[j] == data_[i]);
      }
      if (seen)
      {
        ++duplicates;
      }
    }
    return duplicates;
  }
}
