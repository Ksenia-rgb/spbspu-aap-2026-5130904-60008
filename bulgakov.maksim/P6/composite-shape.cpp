#include "composite-shape.hpp"
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace bulgakov
{
  namespace
  {
    void deleteShapesArray(Shape **shapes, std::size_t count) noexcept
    {
      if (shapes == nullptr)
      {
        return;
      }
      for (std::size_t i = 0; i < count; ++i)
      {
        delete shapes[i];
      }
      delete[] shapes;
    }

    bool appearsBefore(Shape *const *items, std::size_t index, const Shape *shape) noexcept
    {
      for (std::size_t i = 0; i < index; ++i)
      {
        if (items[i] == shape)
        {
          return true;
        }
      }
      return false;
    }
  }

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    Shape **const copies = new Shape *[other.size_]();
    std::size_t copied = 0;
    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        if (other.shapes_[i] == nullptr)
        {
          throw std::logic_error("CompositeShape contains a null pointer");
        }
        if (appearsBefore(other.shapes_, i, other.shapes_[i]))
        {
          continue;
        }
        copies[copied] = other.shapes_[i]->clone();
        ++copied;
      }
    }
    catch (...)
    {
      deleteShapesArray(copies, copied);
      throw;
    }

    shapes_ = copies;
    size_ = copied;
    capacity_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    deleteShapesArray(shapes_, size_);
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      CompositeShape moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  bool CompositeShape::containsAddress(const Shape *shape) const noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (shapes_[i] == shape)
      {
        return true;
      }
    }
    return false;
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape **const new_shapes = new Shape *[new_capacity]();
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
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
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }

    Shape **const new_shapes = new Shape *[size_]();
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  void CompositeShape::reserveForAdditional(std::size_t count)
  {
    if (count > std::numeric_limits< std::size_t >::max() - size_)
    {
      throw std::length_error("CompositeShape is too large");
    }
    reserve(size_ + count);
  }

  void CompositeShape::insertOwned(std::size_t index, Shape *const *items, std::size_t count)
  {
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    if (count == 0)
    {
      return;
    }
    if (count > std::numeric_limits< std::size_t >::max() - size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    const std::size_t required = size_ + count;
    if (required > capacity_)
    {
      std::size_t next_capacity = capacity_ == 0 ? 2 : capacity_ + capacity_ / 2 + 1;
      if (next_capacity < required)
      {
        next_capacity = required;
      }
      reserve(next_capacity);
    }

    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i + count - 1] = shapes_[i - 1];
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      shapes_[index + i] = items[i];
    }
    size_ = required;
  }

  void CompositeShape::insertClones(std::size_t index, Shape *const *items, std::size_t count)
  {
    Shape **const copies = new Shape *[count]();
    std::size_t copied = 0;
    try
    {
      for (; copied < count; ++copied)
      {
        if (items[copied] == nullptr)
        {
          throw std::invalid_argument("Cannot insert a null shape");
        }
        copies[copied] = items[copied]->clone();
      }
      insertOwned(index, copies, count);
      delete[] copies;
    }
    catch (...)
    {
      deleteShapesArray(copies, copied);
      throw;
    }
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::append(Shape *shape)
  {
    add(size_, shape);
  }

  void CompositeShape::append(const CompositeShape &other)
  {
    add(size_, other);
  }

  void CompositeShape::append(CompositeShape &&other)
  {
    add(size_, std::move(other));
  }

  CompositeShape CompositeShape::append(const Shape &shape) const
  {
    return add(size_, shape);
  }

  CompositeShape CompositeShape::append(const CompositeShape &other) const
  {
    return add(size_, other);
  }

  CompositeShape CompositeShape::append(CompositeShape &&other) const
  {
    return add(size_, std::move(other));
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::preappend(Shape *shape)
  {
    add(0, shape);
  }

  void CompositeShape::preappend(const CompositeShape &other)
  {
    add(0, other);
  }

  void CompositeShape::preappend(CompositeShape &&other)
  {
    add(0, std::move(other));
  }

  CompositeShape CompositeShape::preappend(const Shape &shape) const
  {
    return add(0, shape);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape &other) const
  {
    return add(0, other);
  }

  CompositeShape CompositeShape::preappend(CompositeShape &&other) const
  {
    return add(0, std::move(other));
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    std::unique_ptr< Shape > copy(shape.clone());
    reserveForAdditional(1);
    Shape *const owned_shape = copy.get();
    insertOwned(index, &owned_shape, 1);
    copy.release();
  }

  void CompositeShape::add(std::size_t index, Shape *shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    if (containsAddress(shape))
    {
      throw std::invalid_argument("CompositeShape already owns this shape");
    }
    std::unique_ptr< Shape > owned_shape(shape);
    reserveForAdditional(1);
    Shape *const stored_shape = owned_shape.get();
    insertOwned(index, &stored_shape, 1);
    owned_shape.release();
  }

  void CompositeShape::add(std::size_t index, const CompositeShape &other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    if (other.empty())
    {
      return;
    }
    reserveForAdditional(other.size_);
    insertClones(index, other.shapes_, other.size_);
  }

  void CompositeShape::add(std::size_t index, CompositeShape &&other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    if (this == &other || other.empty())
    {
      return;
    }

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (other.shapes_[i] == nullptr || containsAddress(other.shapes_[i])
          || appearsBefore(other.shapes_, i, other.shapes_[i]))
      {
        throw std::invalid_argument("Cannot transfer repeated or null shape pointers with add");
      }
    }

    insertOwned(index, other.shapes_, other.size_);
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape CompositeShape::add(std::size_t index, const Shape &shape) const
  {
    CompositeShape result(*this);
    result.add(index, shape);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t index, const CompositeShape &other) const
  {
    CompositeShape result(*this);
    result.add(index, other);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t index, CompositeShape &&other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    if (this == &other)
    {
      return CompositeShape(*this);
    }
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (other.shapes_[i] == nullptr || containsAddress(other.shapes_[i]))
      {
        throw std::invalid_argument("Cannot transfer a null or already represented shape");
      }
    }

    CompositeShape result(*this);
    result.add(index, std::move(other));
    return result;
  }

  std::size_t CompositeShape::mergeClonesAt(std::size_t index, Shape *const *items, std::size_t count)
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    Shape **const copies = new Shape *[count]();
    std::size_t copied = 0;
    std::size_t duplicates = 0;

    try
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        Shape *const candidate = items[i];
        if (candidate == nullptr)
        {
          throw std::invalid_argument("Cannot merge a null shape");
        }
        if (containsAddress(candidate) || appearsBefore(items, i, candidate))
        {
          ++duplicates;
          continue;
        }
        copies[copied] = candidate->clone();
        ++copied;
      }
      reserveForAdditional(copied);
      insertOwned(index, copies, copied);
      delete[] copies;
      return duplicates;
    }
    catch (...)
    {
      deleteShapesArray(copies, copied);
      throw;
    }
  }

  std::size_t CompositeShape::mergeOwnedAt(std::size_t index, CompositeShape &other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    Shape **const unique_items = new Shape *[other.size_]();
    std::size_t unique_count = 0;
    std::size_t duplicates = 0;

    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        Shape *const candidate = other.shapes_[i];
        if (candidate == nullptr)
        {
          throw std::invalid_argument("Cannot merge a null shape");
        }
        if (containsAddress(candidate) || appearsBefore(other.shapes_, i, candidate))
        {
          ++duplicates;
          continue;
        }
        unique_items[unique_count++] = candidate;
      }

      reserveForAdditional(unique_count);
      insertOwned(index, unique_items, unique_count);
      delete[] unique_items;
      delete[] other.shapes_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
      return duplicates;
    }
    catch (...)
    {
      delete[] unique_items;
      throw;
    }
  }

  CompositeShape CompositeShape::mergeClonesAtConst(std::size_t index, const CompositeShape &other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }

    CompositeShape result(*this);
    if (this == &other)
    {
      return result;
    }

    std::size_t insertion_index = index;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape *const candidate = other.shapes_[i];
      if (candidate == nullptr)
      {
        throw std::invalid_argument("Cannot merge a null shape");
      }
      if (containsAddress(candidate) || appearsBefore(other.shapes_, i, candidate))
      {
        continue;
      }
      result.add(insertion_index, *candidate);
      ++insertion_index;
    }

    return result;
  }

  CompositeShape CompositeShape::mergeOwnedAtConst(std::size_t index, CompositeShape &other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    if (this == &other)
    {
      return CompositeShape(*this);
    }

    CompositeShape result(*this);
    Shape **const unique_items = new Shape *[other.size_]();
    std::size_t unique_count = 0;

    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        Shape *const candidate = other.shapes_[i];
        if (candidate == nullptr)
        {
          throw std::invalid_argument("Cannot merge a null shape");
        }
        if (containsAddress(candidate) || appearsBefore(other.shapes_, i, candidate))
        {
          continue;
        }
        unique_items[unique_count] = candidate;
        ++unique_count;
      }

      result.insertOwned(index, unique_items, unique_count);
      delete[] unique_items;
      delete[] other.shapes_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
      return result;
    }
    catch (...)
    {
      delete[] unique_items;
      throw;
    }
  }

  std::size_t CompositeShape::merge(const Shape &shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t CompositeShape::merge(Shape *shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t CompositeShape::merge(const CompositeShape &other)
  {
    return mergeAt(size_, other);
  }

  std::size_t CompositeShape::merge(CompositeShape &&other)
  {
    return mergeAt(size_, std::move(other));
  }

  CompositeShape CompositeShape::merge(const Shape &shape) const
  {
    return mergeAt(size_, shape);
  }

  CompositeShape CompositeShape::merge(Shape *shape) const
  {
    return mergeAt(size_, shape);
  }

  CompositeShape CompositeShape::merge(const CompositeShape &other) const
  {
    return mergeClonesAtConst(size_, other);
  }

  CompositeShape CompositeShape::merge(CompositeShape &&other) const
  {
    return mergeOwnedAtConst(size_, other);
  }

  std::size_t CompositeShape::merge()
  {
    std::size_t duplicates = 0;
    for (std::size_t read_index = 0; read_index < size_; ++read_index)
    {
      if (appearsBefore(shapes_, read_index, shapes_[read_index]))
      {
        ++duplicates;
      }
      else
      {
        shapes_[read_index - duplicates] = shapes_[read_index];
      }
    }
    size_ -= duplicates;
    return duplicates;
  }

  std::size_t CompositeShape::merge() const
  {
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (appearsBefore(shapes_, i, shapes_[i]))
      {
        ++duplicates;
      }
    }
    return duplicates;
  }

  std::size_t CompositeShape::premerge(const Shape &shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t CompositeShape::premerge(Shape *shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t CompositeShape::premerge(const CompositeShape &other)
  {
    return mergeAt(0, other);
  }

  std::size_t CompositeShape::premerge(CompositeShape &&other)
  {
    return mergeAt(0, std::move(other));
  }

  CompositeShape CompositeShape::premerge(const Shape &shape) const
  {
    return mergeAt(0, shape);
  }

  CompositeShape CompositeShape::premerge(Shape *shape) const
  {
    return mergeAt(0, shape);
  }

  CompositeShape CompositeShape::premerge(const CompositeShape &other) const
  {
    return mergeClonesAtConst(0, other);
  }

  CompositeShape CompositeShape::premerge(CompositeShape &&other) const
  {
    return mergeOwnedAtConst(0, other);
  }

  std::size_t CompositeShape::premerge()
  {
    return merge();
  }

  std::size_t CompositeShape::premerge() const
  {
    return merge();
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    if (containsAddress(&shape))
    {
      return 1;
    }
    add(index, shape);
    return 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, Shape *shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    if (containsAddress(shape))
    {
      return 1;
    }
    std::unique_ptr< Shape > owned_shape(shape);
    reserveForAdditional(1);
    Shape *const stored_shape = owned_shape.get();
    insertOwned(index, &stored_shape, 1);
    owned_shape.release();
    return 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape &other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    if (this == &other)
    {
      return other.size_;
    }
    return mergeClonesAt(index, other.shapes_, other.size_);
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, CompositeShape &&other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    if (this == &other)
    {
      return other.size_;
    }
    return mergeOwnedAt(index, other);
  }

  CompositeShape CompositeShape::mergeAt(std::size_t index, const Shape &shape) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }

    CompositeShape result(*this);
    if (!containsAddress(&shape))
    {
      result.add(index, shape);
    }
    return result;
  }

  CompositeShape CompositeShape::mergeAt(std::size_t index, Shape *shape) const
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }

    CompositeShape result(*this);
    if (containsAddress(shape))
    {
      return result;
    }

    std::unique_ptr< Shape > owned_shape(shape);
    Shape *const stored_shape = owned_shape.get();
    result.insertOwned(index, &stored_shape, 1);
    owned_shape.release();
    return result;
  }

  CompositeShape CompositeShape::mergeAt(std::size_t index, const CompositeShape &other) const
  {
    return mergeClonesAtConst(index, other);
  }

  CompositeShape CompositeShape::mergeAt(std::size_t index, CompositeShape &&other) const
  {
    return mergeOwnedAtConst(index, other);
  }

  std::size_t CompositeShape::mergeAt()
  {
    return merge();
  }

  std::size_t CompositeShape::mergeAt() const
  {
    return merge();
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape index is out of range");
    }
    return get(index);
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape index is out of range");
    }
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape index is out of range");
    }
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range("Cannot dropFirst from an empty CompositeShape");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Cannot dropLast from an empty CompositeShape");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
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

  Shape *CompositeShape::getPtr(std::size_t index) const noexcept
  {
    return shapes_[index];
  }
}
