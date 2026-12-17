#include "composite-shape.hpp"
#include <stdexcept>

bakoz::Shape** bakoz::CompositeShape::cloneArray(Shape* const* source, std::size_t count, std::size_t cap)
{
  if (cap == 0)
  {
    return nullptr;
  }
  Shape** const result = new Shape*[cap];
  std::size_t created = 0;
  try
  {
    for (; created < count; ++created)
    {
      result[created] = source[created]->clone();
    }
  }
  catch (...)
  {
    destroyArray(result, created);
    throw;
  }
  return result;
}

void bakoz::CompositeShape::destroyArray(Shape** arr, std::size_t count) noexcept
{
  for (std::size_t i = 0; i < count; ++i)
  {
    delete arr[i];
  }
  delete[] arr;
}

bool bakoz::CompositeShape::containsAddress(Shape* const* arr, std::size_t count, const Shape* target) noexcept
{
  for (std::size_t i = 0; i < count; ++i)
  {
    if (arr[i] == target)
    {
      return true;
    }
  }
  return false;
}

bakoz::CompositeShape::CompositeShape():
  data_(nullptr),
  size_(0),
  capacity_(0)
{}

bakoz::CompositeShape::CompositeShape(const CompositeShape& other):
  data_(cloneArray(other.data_, other.size_, other.size_)),
  size_(other.size_),
  capacity_(other.size_)
{}

bakoz::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  data_(other.data_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

bakoz::CompositeShape::~CompositeShape()
{
  destroyArray(data_, size_);
}

bakoz::CompositeShape& bakoz::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

bakoz::CompositeShape& bakoz::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    destroyArray(data_, size_);
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

void bakoz::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void bakoz::CompositeShape::reserve(std::size_t new_capacity)
{
  if (new_capacity <= capacity_)
  {
    return;
  }
  Shape** const next = new Shape*[new_capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    next[i] = data_[i];
  }
  delete[] data_;
  data_ = next;
  capacity_ = new_capacity;
}

void bakoz::CompositeShape::shrink()
{
  if (size_ == capacity_)
  {
    return;
  }
  if (size_ == 0)
  {
    delete[] data_;
    data_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape** const next = new Shape*[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    next[i] = data_[i];
  }
  delete[] data_;
  data_ = next;
  capacity_ = size_;
}

void bakoz::CompositeShape::insertRawArray(std::size_t index, Shape* const* items, std::size_t count)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (count == 0)
  {
    return;
  }
  const std::size_t required = size_ + count;
  if (required > capacity_)
  {
    constexpr std::size_t growth_factor = 2;
    const std::size_t next_cap = (capacity_ * growth_factor > required) ? (capacity_ * growth_factor) : required;
    reserve(next_cap);
  }
  for (std::size_t i = size_; i > index; --i)
  {
    data_[i + count - 1] = data_[i - 1];
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    data_[index + i] = items[i];
  }
  size_ = required;
}

std::size_t bakoz::CompositeShape::mergeRawArray(
    std::size_t index, Shape* const* items, std::size_t count, bool take_ownership)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (count == 0)
  {
    return 0;
  }
  Shape** const source_accepted = new Shape*[count];
  Shape** const prepared = new Shape*[count];
  std::size_t accepted_count = 0;
  std::size_t duplicates = 0;
  try
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      Shape* const candidate = items[i];
      if (candidate == nullptr)
      {
        throw std::invalid_argument("Shape pointer must not be null");
      }
      if (containsAddress(data_, size_, candidate) || containsAddress(source_accepted, accepted_count, candidate))
      {
        ++duplicates;
      }
      else
      {
        source_accepted[accepted_count] = candidate;
        prepared[accepted_count] = take_ownership ? candidate : candidate->clone();
        ++accepted_count;
      }
    }
    insertRawArray(index, prepared, accepted_count);
  }
  catch (...)
  {
    if (!take_ownership)
    {
      for (std::size_t i = 0; i < accepted_count; ++i)
      {
        delete prepared[i];
      }
    }
    delete[] prepared;
    delete[] source_accepted;
    throw;
  }
  delete[] prepared;
  delete[] source_accepted;
  return duplicates;
}

void bakoz::CompositeShape::add(std::size_t index, Shape* shape)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer must not be null");
  }
  try
  {
    insertRawArray(index, &shape, 1);
  }
  catch (...)
  {
    delete shape;
    throw;
  }
}

void bakoz::CompositeShape::add(std::size_t index, const CompositeShape& other)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  Shape** const cloned = cloneArray(other.data_, other.size_, other.size_);
  try
  {
    insertRawArray(index, cloned, other.size_);
  }
  catch (...)
  {
    destroyArray(cloned, other.size_);
    throw;
  }
  delete[] cloned;
}

void bakoz::CompositeShape::add(std::size_t index, CompositeShape&& other)
{
  insertRawArray(index, other.data_, other.size_);
  delete[] other.data_;
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

bakoz::CompositeShape bakoz::CompositeShape::add(std::size_t index, Shape* shape) const
{
  CompositeShape result(*this);
  result.add(index, shape);
  return result;
}

bakoz::CompositeShape bakoz::CompositeShape::add(std::size_t index, const CompositeShape& other) const
{
  CompositeShape result(*this);
  result.add(index, other);
  return result;
}

bakoz::CompositeShape bakoz::CompositeShape::add(std::size_t index, CompositeShape&& other) const
{
  CompositeShape result(*this);
  result.add(index, std::move(other));
  return result;
}

void bakoz::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void bakoz::CompositeShape::preappend(const CompositeShape& other)
{
  add(0, other);
}

void bakoz::CompositeShape::preappend(CompositeShape&& other)
{
  add(0, std::move(other));
}

bakoz::CompositeShape bakoz::CompositeShape::preappend(Shape* shape) const
{
  return add(0, shape);
}

bakoz::CompositeShape bakoz::CompositeShape::preappend(const CompositeShape& other) const
{
  return add(0, other);
}

bakoz::CompositeShape bakoz::CompositeShape::preappend(CompositeShape&& other) const
{
  return add(0, std::move(other));
}

void bakoz::CompositeShape::append(Shape* shape)
{
  add(size_, shape);
}

void bakoz::CompositeShape::append(const CompositeShape& other)
{
  add(size_, other);
}

void bakoz::CompositeShape::append(CompositeShape&& other)
{
  add(size_, std::move(other));
}

bakoz::CompositeShape bakoz::CompositeShape::append(Shape* shape) const
{
  return add(size_, shape);
}

bakoz::CompositeShape bakoz::CompositeShape::append(const CompositeShape& other) const
{
  return add(size_, other);
}

bakoz::CompositeShape bakoz::CompositeShape::append(CompositeShape&& other) const
{
  return add(size_, std::move(other));
}

std::size_t bakoz::CompositeShape::merge()
{
  std::size_t write_pos = 0;
  std::size_t removed = 0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    if (containsAddress(data_, write_pos, data_[i]))
    {
      ++removed;
    }
    else
    {
      data_[write_pos] = data_[i];
      ++write_pos;
    }
  }
  size_ = write_pos;
  return removed;
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::merge() const
{
  CompositeShape result;
  std::size_t removed = 0;
  if (size_ == 0)
  {
    return merge_result_t(std::move(result), 0);
  }
  Shape** const unique_ptrs = new Shape*[size_];
  std::size_t unique_count = 0;
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsAddress(unique_ptrs, unique_count, data_[i]))
      {
        ++removed;
      }
      else
      {
        unique_ptrs[unique_count] = data_[i];
        ++unique_count;
      }
    }
    result.reserve(unique_count);
    for (std::size_t i = 0; i < unique_count; ++i)
    {
      result.append(unique_ptrs[i]->clone());
    }
  }
  catch (...)
  {
    delete[] unique_ptrs;
    throw;
  }
  delete[] unique_ptrs;
  return merge_result_t(std::move(result), removed);
}

std::size_t bakoz::CompositeShape::premerge()
{
  return merge();
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::premerge() const
{
  return merge();
}

std::size_t bakoz::CompositeShape::mergeAt()
{
  return merge();
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::mergeAt() const
{
  return merge();
}

std::size_t bakoz::CompositeShape::mergeAt(std::size_t index, Shape* shape)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer must not be null");
  }
  if (index > size_)
  {
    delete shape;
    throw std::out_of_range("Index out of range");
  }
  if (containsAddress(data_, size_, shape))
  {
    return 1;
  }
  try
  {
    insertRawArray(index, &shape, 1);
  }
  catch (...)
  {
    delete shape;
    throw;
  }
  return 0;
}

std::size_t bakoz::CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
{
  if (this == &other)
  {
    return merge();
  }
  return mergeRawArray(index, other.data_, other.size_, false);
}

std::size_t bakoz::CompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
{
  if (this == &other)
  {
    return merge();
  }
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  const std::size_t removed = mergeRawArray(index, other.data_, other.size_, true);
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    if (!containsAddress(data_, size_, other.data_[i]) && !containsAddress(other.data_, i, other.data_[i]))
    {
      delete other.data_[i];
    }
  }
  delete[] other.data_;
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
  return removed;
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::mergeAt(std::size_t index, Shape* shape) const
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer must not be null");
  }
  if (index > size_)
  {
    delete shape;
    throw std::out_of_range("Index out of range");
  }
  const bool is_dup = containsAddress(data_, size_, shape);
  CompositeShape result;
  result.reserve(size_ + (is_dup ? 0 : 1));
  try
  {
    for (std::size_t i = 0; i < index; ++i)
    {
      result.append(data_[i]->clone());
    }
    if (!is_dup)
    {
      result.append(shape);
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      result.append(data_[i]->clone());
    }
  }
  catch (...)
  {
    if (!is_dup && result.size() <= index)
    {
      delete shape;
    }
    throw;
  }
  return merge_result_t(std::move(result), is_dup ? 1 : 0);
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::mergeAt(std::size_t i, const CompositeShape& other) const
{
  if (i > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (this == &other)
  {
    return merge();
  }
  CompositeShape result;
  std::size_t removed = 0;
  if (other.size_ == 0)
  {
    result = *this;
    return merge_result_t(std::move(result), 0);
  }
  Shape** const accepted_src = new Shape*[other.size_];
  std::size_t accepted_count = 0;
  try
  {
    for (std::size_t j = 0; j < other.size_; ++j)
    {
      Shape* const candidate = other.data_[j];
      if (containsAddress(data_, size_, candidate) || containsAddress(accepted_src, accepted_count, candidate))
      {
        ++removed;
      }
      else
      {
        accepted_src[accepted_count] = candidate;
        ++accepted_count;
      }
    }
    result.reserve(size_ + accepted_count);
    for (std::size_t j = 0; j < i; ++j)
    {
      result.append(data_[j]->clone());
    }
    for (std::size_t j = 0; j < accepted_count; ++j)
    {
      result.append(accepted_src[j]->clone());
    }
    for (std::size_t j = i; j < size_; ++j)
    {
      result.append(data_[j]->clone());
    }
  }
  catch (...)
  {
    delete[] accepted_src;
    throw;
  }
  delete[] accepted_src;
  return merge_result_t(std::move(result), removed);
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::mergeAt(std::size_t index, CompositeShape&& other) const
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (this == &other)
  {
    merge_result_t res = merge();
    other.clear();
    return res;
  }
  CompositeShape result;
  std::size_t removed = 0;
  result.reserve(size_ + other.size_);
  for (std::size_t j = 0; j < index; ++j)
  {
    result.append(data_[j]->clone());
  }
  for (std::size_t j = 0; j < other.size_; ++j)
  {
    Shape* const candidate = other.data_[j];
    if (containsAddress(data_, size_, candidate) || containsAddress(other.data_, j, candidate))
    {
      ++removed;
    }
    else
    {
      result.append(candidate);
    }
  }
  for (std::size_t j = index; j < size_; ++j)
  {
    result.append(data_[j]->clone());
  }
  for (std::size_t j = 0; j < other.size_; ++j)
  {
    if (!containsAddress(data_, size_, other.data_[j]) && !containsAddress(other.data_, j, other.data_[j]))
    {
      other.data_[j] = nullptr;
    }
  }
  other.clear();
  other.shrink();
  return merge_result_t(std::move(result), removed);
}

std::size_t bakoz::CompositeShape::merge(Shape* shape)
{
  return mergeAt(size_, shape);
}

std::size_t bakoz::CompositeShape::merge(const CompositeShape& other)
{
  return mergeAt(size_, other);
}

std::size_t bakoz::CompositeShape::merge(CompositeShape&& other)
{
  return mergeAt(size_, std::move(other));
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::merge(Shape* shape) const
{
  return mergeAt(size_, shape);
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::merge(const CompositeShape& other) const
{
  return mergeAt(size_, other);
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::merge(CompositeShape&& other) const
{
  return mergeAt(size_, std::move(other));
}

std::size_t bakoz::CompositeShape::premerge(Shape* shape)
{
  return mergeAt(0, shape);
}

std::size_t bakoz::CompositeShape::premerge(const CompositeShape& other)
{
  return mergeAt(0, other);
}

std::size_t bakoz::CompositeShape::premerge(CompositeShape&& other)
{
  return mergeAt(0, std::move(other));
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::premerge(Shape* shape) const
{
  return mergeAt(0, shape);
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::premerge(const CompositeShape& other) const
{
  return mergeAt(0, other);
}

bakoz::CompositeShape::merge_result_t bakoz::CompositeShape::premerge(CompositeShape&& other) const
{
  return mergeAt(0, std::move(other));
}

bakoz::Shape& bakoz::CompositeShape::first()
{
  return at(0);
}

const bakoz::Shape& bakoz::CompositeShape::first() const
{
  return at(0);
}

bakoz::Shape& bakoz::CompositeShape::last()
{
  if (size_ == 0)
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *data_[size_ - 1];
}

const bakoz::Shape& bakoz::CompositeShape::last() const
{
  if (size_ == 0)
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *data_[size_ - 1];
}

bakoz::Shape& bakoz::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *data_[index];
}

const bakoz::Shape& bakoz::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *data_[index];
}

bakoz::Shape& bakoz::CompositeShape::get(std::size_t index) noexcept
{
  return *data_[index];
}

const bakoz::Shape& bakoz::CompositeShape::get(std::size_t index) const noexcept
{
  return *data_[index];
}

void bakoz::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  delete data_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    data_[i - 1] = data_[i];
  }
  --size_;
}

void bakoz::CompositeShape::dropFirst() noexcept
{
  if (size_ == 0)
  {
    return;
  }
  delete data_[0];
  for (std::size_t i = 1; i < size_; ++i)
  {
    data_[i - 1] = data_[i];
  }
  --size_;
}

void bakoz::CompositeShape::dropLast() noexcept
{
  if (size_ == 0)
  {
    return;
  }
  delete data_[size_ - 1];
  --size_;
}

void bakoz::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete data_[i];
  }
  size_ = 0;
}

std::size_t bakoz::CompositeShape::size() const noexcept
{
  return size_;
}

bool bakoz::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

std::size_t bakoz::CompositeShape::capacity() const noexcept
{
  return capacity_;
}
