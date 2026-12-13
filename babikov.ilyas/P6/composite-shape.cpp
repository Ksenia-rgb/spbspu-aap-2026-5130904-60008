#include <stdexcept>
#include <string>
#include <utility>

#include "composite-shape.hpp"

namespace babikov
{
  namespace
  {
    const std::string NULL_SHAPE_ERR = "Shape pointer cannot be null";
    const std::string OUT_OF_RANGE_ERR = "Index out of range";
    const std::string EMPTY_COMP_ERR = "CompositeShape is empty";
    const std::string SELF_INSERT_ERR = "Self-insertion is not allowed";
    const std::string SMALL_CAP_ERR = "New capacity is less than size";
  }

  CompositeShape::CompositeShape() noexcept:
    data_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    data_(other.size_ > 0 ? new Shape*[other.size_] : nullptr),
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
      clear();
      delete[] data_;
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
    if (this != &other)
    {
      CompositeShape temp(other);
      swap(temp);
    }

    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] data_;

      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;

      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }

    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] data_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  bool CompositeShape::containsAddress(
    const Shape* ptr,
    std::size_t limit
  ) const noexcept
  {
    for (std::size_t i = 0; i < limit; ++i)
    {
      if (data_[i] == ptr)
      {
        return true;
      }
    }

    return false;
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity < size_)
    {
      throw std::invalid_argument(SMALL_CAP_ERR);
    }

    if (new_capacity == capacity_)
    {
      return;
    }

    Shape** new_data = new_capacity > 0 ? new Shape*[new_capacity] : nullptr;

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
    reserve(size_);
  }

  void CompositeShape::add(Shape* shape, std::size_t index)
  {
    if (!shape)
    {
      throw std::invalid_argument(NULL_SHAPE_ERR);
    }

    if (index > size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    if (size_ == capacity_)
    {
      const std::size_t next_cap = capacity_ == 0 ? 1 : capacity_ * 2;
      reserve(next_cap);
    }

    for (std::size_t i = size_; i > index; --i)
    {
      data_[i] = data_[i - 1];
    }

    data_[index] = shape;
    ++size_;
  }

  void CompositeShape::append(Shape* shape)
  {
    add(shape, size_);
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(shape, 0);
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    Shape* cloned = shape.clone();

    try
    {
      add(cloned, index);
    }
    catch (...)
    {
      delete cloned;
      throw;
    }
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::add(const CompositeShape& other, std::size_t index)
  {
    if (this == &other)
    {
      throw std::invalid_argument(SELF_INSERT_ERR);
    }

    if (index > size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    if (other.empty())
    {
      return;
    }

    CompositeShape copy(other);
    add(std::move(copy), index);
  }

  void CompositeShape::add(CompositeShape&& other, std::size_t index)
  {
    if (this == &other)
    {
      throw std::invalid_argument(SELF_INSERT_ERR);
    }

    if (index > size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    if (other.empty())
    {
      return;
    }

    const std::size_t total = size_ + other.size_;

    if (total > capacity_)
    {
      std::size_t next_cap = capacity_ == 0 ? 1 : capacity_;

      while (next_cap < total)
      {
        next_cap *= 2;
      }

      reserve(next_cap);
    }

    for (std::size_t i = size_; i > index; --i)
    {
      data_[i + other.size_ - 1] = data_[i - 1];
    }

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      data_[index + i] = other.data_[i];
      other.data_[i] = nullptr;
    }

    size_ = total;
    other.size_ = 0;
  }

  CompositeShape CompositeShape::add(
    const CompositeShape& other,
    std::size_t index
  ) const
  {
    CompositeShape result(*this);
    result.add(other, index);

    return result;
  }

  CompositeShape CompositeShape::add(
    CompositeShape&& other,
    std::size_t index
  ) const
  {
    CompositeShape result(*this);
    result.add(std::move(other), index);

    return result;
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    add(other, size_);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    add(std::move(other), size_);
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    return add(other, size_);
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    return add(std::move(other), size_);
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    add(other, 0);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    add(std::move(other), 0);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    return add(other, 0);
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    return add(std::move(other), 0);
  }

    std::size_t CompositeShape::mergeAt(Shape* shape, std::size_t index)
  {
    if (!shape)
    {
      throw std::invalid_argument(NULL_SHAPE_ERR);
    }

    if (index > size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    if (containsAddress(shape, size_))
    {
      return 1;
    }

    add(shape, index);

    return 0;
  }

  std::size_t CompositeShape::merge(Shape* shape)
  {
    return mergeAt(shape, size_);
  }

  std::size_t CompositeShape::premerge(Shape* shape)
  {
    return mergeAt(shape, 0);
  }

  std::size_t CompositeShape::mergeAt(
    const CompositeShape& other,
    std::size_t index
  )
  {
    if (this == &other)
    {
      throw std::invalid_argument(SELF_INSERT_ERR);
    }

    if (index > size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    CompositeShape filtered;
    std::size_t duplicates = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      const bool in_self = containsAddress(other.data_[i], size_);
      const bool in_other = other.containsAddress(other.data_[i], i);

      if (in_self || in_other)
      {
        ++duplicates;
      }
      else
      {
        filtered.append(*other.data_[i]);
      }
    }

    add(std::move(filtered), index);

    return duplicates;
  }

  std::size_t CompositeShape::mergeAt(
    CompositeShape&& other,
    std::size_t index
  )
  {
    if (this == &other)
    {
      throw std::invalid_argument(SELF_INSERT_ERR);
    }

    if (index > size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    CompositeShape filtered;
    std::size_t duplicates = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* current = other.data_[i];
      other.data_[i] = nullptr;

      const bool in_self = containsAddress(current, size_);
      const bool in_filt = filtered.containsAddress(current, filtered.size_);

      if (in_self || in_filt)
      {
        delete current;
        ++duplicates;
      }
      else
      {
        filtered.append(current);
      }
    }

    other.size_ = 0;
    add(std::move(filtered), index);

    return duplicates;
  }

  CompositeShape CompositeShape::mergeAt(
    const CompositeShape& other,
    std::size_t index
  ) const
  {
    CompositeShape result(*this);
    result.mergeAt(other, index);

    return result;
  }

  CompositeShape CompositeShape::mergeAt(
    CompositeShape&& other,
    std::size_t index
  ) const
  {
    CompositeShape result(*this);
    result.mergeAt(std::move(other), index);

    return result;
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeAt(other, size_);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    return mergeAt(std::move(other), size_);
  }

  CompositeShape CompositeShape::merge(const CompositeShape& other) const
  {
    return mergeAt(other, size_);
  }

  CompositeShape CompositeShape::merge(CompositeShape&& other) const
  {
    return mergeAt(std::move(other), size_);
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeAt(other, 0);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return mergeAt(std::move(other), 0);
  }

  CompositeShape CompositeShape::premerge(const CompositeShape& other) const
  {
    return mergeAt(other, 0);
  }

  CompositeShape CompositeShape::premerge(CompositeShape&& other) const
  {
    return mergeAt(std::move(other), 0);
  }

  std::size_t CompositeShape::merge()
  {
    std::size_t duplicates = 0;
    std::size_t write_idx = 0;

    for (std::size_t read_idx = 0; read_idx < size_; ++read_idx)
    {
      if (containsAddress(data_[read_idx], write_idx))
      {
        ++duplicates;
      }
      else
      {
        data_[write_idx] = data_[read_idx];
        ++write_idx;
      }
    }

    for (std::size_t i = write_idx; i < size_; ++i)
    {
      data_[i] = nullptr;
    }

    size_ = write_idx;

    return duplicates;
  }

  CompositeShape CompositeShape::merge() const
  {
    CompositeShape result(*this);
    result.merge();

    return result;
  }

  Shape* CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMP_ERR);
    }

    return data_[0];
  }

  const Shape* CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMP_ERR);
    }

    return data_[0];
  }

  Shape* CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMP_ERR);
    }

    return data_[size_ - 1];
  }

  const Shape* CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMP_ERR);
    }

    return data_[size_ - 1];
  }

  Shape* CompositeShape::get(std::size_t index) noexcept
  {
    return data_[index];
  }

  const Shape* CompositeShape::get(std::size_t index) const noexcept
  {
    return data_[index];
  }

  Shape* CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    return data_[index];
  }

  const Shape* CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    return data_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(OUT_OF_RANGE_ERR);
    }

    delete data_[index];

    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      data_[i] = data_[i + 1];
    }

    --size_;
    data_[size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMP_ERR);
    }

    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMP_ERR);
    }

    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete data_[i];
      data_[i] = nullptr;
    }

    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
}

