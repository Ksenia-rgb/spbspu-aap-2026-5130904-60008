#include "composite.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

teplikov::Composite::Composite(const Composite& other):
  shapes_()
{
  shapes_.reserve(other.size());
  for (std::size_t index = 0; index < other.size(); ++index)
  {
    const pointer& shape = other.shapes_[index];
    const auto previous = std::find(other.shapes_.begin(), other.shapes_.begin() + index, shape);
    if (previous == other.shapes_.begin() + index)
    {
      shapes_.push_back(pointer(shape->clone()));
    }
    else
    {
      shapes_.push_back(shapes_[previous - other.shapes_.begin()]);
    }
  }
}

teplikov::Composite& teplikov::Composite::operator=(const Composite& other)
{
  if (this != &other)
  {
    Composite copy(other);
    shapes_.swap(copy.shapes_);
  }
  return *this;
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
  shapes_.insert(shapes_.begin() + index, std::move(shape));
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
  shapes_.insert(shapes_.begin() + index, other.shapes_.begin(), other.shapes_.end());
  other.clear();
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

teplikov::Composite::pointer teplikov::Composite::selectShape(const Shape& shape) const
{
  for (const pointer& item : shapes_)
  {
    if (item.get() == &shape)
    {
      return item;
    }
  }
  return pointer(shape.clone());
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
    if (std::find(result.shapes_.begin(), result.shapes_.end(), item) == result.shapes_.end())
    {
      result.shapes_.push_back(item);
      if (position < index)
      {
        ++insertion;
      }
    }
  }

  for (const pointer& item : other.shapes_)
  {
    if (std::find(result.shapes_.begin(), result.shapes_.end(), item) == result.shapes_.end())
    {
      result.shapes_.insert(result.shapes_.begin() + insertion, item);
      ++insertion;
    }
  }

  const std::size_t removed = size() + other.size() - result.size();
  return {std::move(result), removed};
}

std::size_t teplikov::Composite::mergeAt(std::size_t index, const Composite& other)
{
  MergeResult result = collectUnique(index, other);
  shapes_.swap(result.first.shapes_);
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
  for (pointer& item : result.first.shapes_)
  {
    if (std::find(shapes_.begin(), shapes_.end(), item) != shapes_.end())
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
  return *shapes_.at(index);
}

const teplikov::Shape& teplikov::Composite::at(std::size_t index) const
{
  return *shapes_.at(index);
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
  shapes_.erase(shapes_.begin() + index);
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
  shapes_.clear();
}

std::size_t teplikov::Composite::size() const noexcept
{
  return shapes_.size();
}

bool teplikov::Composite::empty() const noexcept
{
  return shapes_.empty();
}

void teplikov::Composite::reserve(std::size_t capacity)
{
  shapes_.reserve(capacity);
}

void teplikov::Composite::shrink()
{
  shapes_.shrink_to_fit();
}

std::size_t teplikov::Composite::capacity() const noexcept
{
  return shapes_.capacity();
}
