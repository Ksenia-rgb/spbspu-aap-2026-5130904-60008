#include "composite.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

teplikov::Composite::Composite(const Composite& other)
{
  reserve(other.size());
  for (std::size_t index = 0; index < other.size(); ++index)
  {
    const pointer& shape = other.shapes_[index];
    const std::size_t previous = other.findShape(*shape);
    shapes_[index] = previous == index ? pointer(shape->clone()) : shapes_[previous];
    ++size_;
  }
}

teplikov::Composite::Composite(Composite&& other) noexcept
{
  swap(other);
}

void teplikov::Composite::swap(Composite& other) noexcept
{
  shapes_.swap(other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

teplikov::Composite& teplikov::Composite::operator=(Composite&& other) noexcept
{
  Composite moved(std::move(other));
  swap(moved);
  return *this;
}

teplikov::Composite& teplikov::Composite::operator=(const Composite& other)
{
  if (this != &other)
  {
    Composite copy(other);
    swap(copy);
  }
  return *this;
}

void teplikov::Composite::insert(std::size_t index, pointer* items, std::size_t count)
{
  if (count == 0)
  {
    return;
  }
  const std::size_t limit = std::numeric_limits< std::size_t >::max() / sizeof(pointer);
  if (count > limit - size_)
  {
    throw std::length_error("Too many shapes");
  }
  if (size_ + count > capacity_)
  {
    const std::size_t growth = capacity_ > limit / 2 ? limit : capacity_ * 2;
    reserve(std::max(size_ + count, growth));
  }
  for (std::size_t pos = size_; pos > index; --pos)
  {
    shapes_[pos + count - 1] = std::move(shapes_[pos - 1]);
  }
  for (std::size_t pos = 0; pos < count; ++pos)
  {
    shapes_[index + pos] = std::move(items[pos]);
  }
  size_ += count;
}

void teplikov::Composite::add(std::size_t index, const Shape& shape)
{
  add(index, pointer(shape.clone()));
}

void teplikov::Composite::append(const Shape& shape)
{
  add(size(), shape);
}

void teplikov::Composite::preappend(const Shape& shape)
{
  add(0, shape);
}

void teplikov::Composite::add(std::size_t index, pointer shape)
{
  if ((index > size()) || !shape)
  {
    throw std::out_of_range("Invalid insertion index or empty shape");
  }
  insert(index, &shape, 1);
}

void teplikov::Composite::append(pointer shape)
{
  add(size(), std::move(shape));
}

void teplikov::Composite::preappend(pointer shape)
{
  add(0, std::move(shape));
}

void teplikov::Composite::add(std::size_t index, const Composite& other)
{
  Composite copy(other);
  add(index, std::move(copy));
}

void teplikov::Composite::append(const Composite& other)
{
  add(size(), other);
}

void teplikov::Composite::preappend(const Composite& other)
{
  add(0, other);
}

void teplikov::Composite::add(std::size_t index, Composite&& other)
{
  if (index > size())
  {
    throw std::out_of_range("Invalid insertion index");
  }
  if (this == &other)
  {
    Composite copy(other);
    add(index, std::move(copy));
    return;
  }
  insert(index, other.shapes_.get(), other.size());
  other.size_ = 0;
}

void teplikov::Composite::append(Composite&& other)
{
  add(size(), std::move(other));
}

void teplikov::Composite::preappend(Composite&& other)
{
  add(0, std::move(other));
}

teplikov::Composite teplikov::Composite::add(std::size_t index, const Shape& shape) const
{
  Composite result(*this);
  result.add(index, shape);
  return result;
}

teplikov::Composite teplikov::Composite::append(const Shape& shape) const
{
  return add(size(), shape);
}

teplikov::Composite teplikov::Composite::preappend(const Shape& shape) const
{
  return add(0, shape);
}

teplikov::Composite teplikov::Composite::add(std::size_t index, pointer shape) const
{
  Composite result(*this);
  result.add(index, std::move(shape));
  return result;
}

teplikov::Composite teplikov::Composite::append(pointer shape) const
{
  return add(size(), std::move(shape));
}

teplikov::Composite teplikov::Composite::preappend(pointer shape) const
{
  return add(0, std::move(shape));
}

teplikov::Composite teplikov::Composite::add(std::size_t index, const Composite& other) const
{
  Composite result(*this);
  result.add(index, other);
  return result;
}

teplikov::Composite teplikov::Composite::append(const Composite& other) const
{
  return add(size(), other);
}

teplikov::Composite teplikov::Composite::preappend(const Composite& other) const
{
  return add(0, other);
}

teplikov::Composite teplikov::Composite::add(std::size_t index, Composite&& other) const
{
  Composite result(*this);
  result.add(index, std::move(other));
  return result;
}

teplikov::Composite teplikov::Composite::append(Composite&& other) const
{
  return add(size(), std::move(other));
}

teplikov::Composite teplikov::Composite::preappend(Composite&& other) const
{
  return add(0, std::move(other));
}

std::size_t teplikov::Composite::findShape(const Shape& shape) const noexcept
{
  for (std::size_t index = 0; index < size_; ++index)
  {
    if (shapes_[index].get() == &shape)
    {
      return index;
    }
  }
  return size_;
}

teplikov::Composite::pointer teplikov::Composite::selectShape(const Shape& shape) const
{
  const std::size_t index = findShape(shape);
  return index == size_ ? pointer(shape.clone()) : shapes_[index];
}

teplikov::Composite::MergeResult teplikov::Composite::collectUnique(std::size_t index, const Composite& other) const
{
  if (index > size())
  {
    throw std::out_of_range("Invalid insertion index");
  }

  Composite result;
  std::size_t insertion = 0;
  for (std::size_t position = 0; position < size(); ++position)
  {
    const pointer& item = shapes_[position];
    if (result.findShape(*item) == result.size())
    {
      result.append(item);
      if (position < index)
      {
        ++insertion;
      }
    }
  }

  for (std::size_t position = 0; position < other.size(); ++position)
  {
    const pointer& item = other.shapes_[position];
    if (result.findShape(*item) == result.size())
    {
      result.add(insertion, item);
      ++insertion;
    }
  }

  const std::size_t removed = size() + other.size() - result.size();
  return {std::move(result), removed};
}

std::size_t teplikov::Composite::mergeAt(std::size_t index, const Composite& other)
{
  MergeResult result = collectUnique(index, other);
  swap(result.first);
  return result.second;
}

std::size_t teplikov::Composite::mergeAt(std::size_t index, Composite&& other)
{
  const std::size_t removed = mergeAt(index, other);
  if (this != &other)
  {
    other.clear();
  }
  return removed;
}

teplikov::Composite::MergeResult teplikov::Composite::mergeAt(std::size_t index, const Composite& other) const
{
  const MergeResult selected = collectUnique(index, other);
  return {selected.first, selected.second};
}

teplikov::Composite::MergeResult teplikov::Composite::mergeAt(std::size_t index, Composite&& other) const
{
  MergeResult result = collectUnique(index, other);
  for (std::size_t pos = 0; pos < result.first.size(); ++pos)
  {
    pointer& item = result.first.shapes_[pos];
    if (findShape(*item) != size_)
    {
      item = pointer(item->clone());
    }
  }
  if (this != &other)
  {
    other.clear();
  }
  return result;
}

std::size_t teplikov::Composite::merge(const Shape& shape)
{
  return mergeAt(size(), selectShape(shape));
}

std::size_t teplikov::Composite::merge(pointer shape)
{
  Composite source;
  source.append(std::move(shape));
  return mergeAt(size(), std::move(source));
}

std::size_t teplikov::Composite::merge(const Composite& other)
{
  return mergeAt(size(), other);
}

std::size_t teplikov::Composite::merge(Composite&& other)
{
  return mergeAt(size(), std::move(other));
}

std::size_t teplikov::Composite::merge()
{
  return mergeAt(0, Composite{});
}

teplikov::Composite::MergeResult teplikov::Composite::merge(const Shape& shape) const
{
  return mergeAt(size(), selectShape(shape));
}

teplikov::Composite::MergeResult teplikov::Composite::merge(pointer shape) const
{
  Composite source;
  source.append(std::move(shape));
  return mergeAt(size(), std::move(source));
}

teplikov::Composite::MergeResult teplikov::Composite::merge(const Composite& other) const
{
  return mergeAt(size(), other);
}

teplikov::Composite::MergeResult teplikov::Composite::merge(Composite&& other) const
{
  return mergeAt(size(), std::move(other));
}

teplikov::Composite::MergeResult teplikov::Composite::merge() const
{
  return mergeAt(0, Composite{});
}

std::size_t teplikov::Composite::premerge(const Shape& shape)
{
  return mergeAt(0, selectShape(shape));
}

std::size_t teplikov::Composite::premerge(pointer shape)
{
  Composite source;
  source.append(std::move(shape));
  return mergeAt(0, std::move(source));
}

std::size_t teplikov::Composite::premerge(const Composite& other)
{
  return mergeAt(0, other);
}

std::size_t teplikov::Composite::premerge(Composite&& other)
{
  return mergeAt(0, std::move(other));
}

std::size_t teplikov::Composite::premerge()
{
  return mergeAt(0, Composite{});
}

teplikov::Composite::MergeResult teplikov::Composite::premerge(const Shape& shape) const
{
  return mergeAt(0, selectShape(shape));
}

teplikov::Composite::MergeResult teplikov::Composite::premerge(pointer shape) const
{
  Composite source;
  source.append(std::move(shape));
  return mergeAt(0, std::move(source));
}

teplikov::Composite::MergeResult teplikov::Composite::premerge(const Composite& other) const
{
  return mergeAt(0, other);
}

teplikov::Composite::MergeResult teplikov::Composite::premerge(Composite&& other) const
{
  return mergeAt(0, std::move(other));
}

teplikov::Composite::MergeResult teplikov::Composite::premerge() const
{
  return mergeAt(0, Composite{});
}

std::size_t teplikov::Composite::mergeAt(std::size_t index, const Shape& shape)
{
  return mergeAt(index, selectShape(shape));
}

std::size_t teplikov::Composite::mergeAt(std::size_t index, pointer shape)
{
  Composite source;
  source.append(std::move(shape));
  return mergeAt(index, std::move(source));
}

std::size_t teplikov::Composite::mergeAt()
{
  return mergeAt(0, Composite{});
}

teplikov::Composite::MergeResult teplikov::Composite::mergeAt(std::size_t index, const Shape& shape) const
{
  return mergeAt(index, selectShape(shape));
}

teplikov::Composite::MergeResult teplikov::Composite::mergeAt(std::size_t index, pointer shape) const
{
  Composite source;
  source.append(std::move(shape));
  return mergeAt(index, std::move(source));
}

teplikov::Composite::MergeResult teplikov::Composite::mergeAt() const
{
  return mergeAt(0, Composite{});
}

teplikov::Shape& teplikov::Composite::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return *shapes_[index];
}

const teplikov::Shape& teplikov::Composite::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return *shapes_[index];
}

teplikov::Shape& teplikov::Composite::get(std::size_t index)
{
  return at(index);
}

const teplikov::Shape& teplikov::Composite::get(std::size_t index) const
{
  return at(index);
}

teplikov::Shape& teplikov::Composite::first()
{
  return at(0);
}

const teplikov::Shape& teplikov::Composite::first() const
{
  return at(0);
}

teplikov::Shape& teplikov::Composite::last()
{
  return at(size() - 1);
}

const teplikov::Shape& teplikov::Composite::last() const
{
  return at(size() - 1);
}

void teplikov::Composite::remove(std::size_t index)
{
  if (index >= size())
  {
    throw std::out_of_range("Invalid removal index");
  }
  for (std::size_t pos = index + 1; pos < size_; ++pos)
  {
    shapes_[pos - 1] = std::move(shapes_[pos]);
  }
  shapes_[--size_].reset();
}

void teplikov::Composite::dropFirst()
{
  remove(0);
}

void teplikov::Composite::dropLast()
{
  remove(size() - 1);
}

void teplikov::Composite::clear() noexcept
{
  while (size_ != 0)
  {
    shapes_[--size_].reset();
  }
}

std::size_t teplikov::Composite::size() const noexcept
{
  return size_;
}

bool teplikov::Composite::empty() const noexcept
{
  return size_ == 0;
}

void teplikov::Composite::reserve(std::size_t capacity)
{
  if (capacity > capacity_)
  {
    reallocate(capacity);
  }
}

void teplikov::Composite::shrink()
{
  if (size_ < capacity_)
  {
    reallocate(size_);
  }
}

void teplikov::Composite::reallocate(std::size_t capacity)
{
  std::unique_ptr< pointer[] > storage;
  if (capacity != 0)
  {
    storage = std::make_unique< pointer[] >(capacity);
  }
  for (std::size_t index = 0; index < size_; ++index)
  {
    storage[index] = std::move(shapes_[index]);
  }
  shapes_.swap(storage);
  capacity_ = capacity;
}

std::size_t teplikov::Composite::capacity() const noexcept
{
  return capacity_;
}
