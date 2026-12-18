#include "composite-shape.hpp"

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

    bool hasAddressInRange(Shape *const *arr, std::size_t count, const Shape *target) noexcept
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
    Shape **newShapes = new Shape *[other.size_]();
    std::size_t cloned = 0;
    try
    {
      for (; cloned < other.size_; ++cloned)
      {
        newShapes[cloned] = other.shapes_[cloned]->clone();
      }
    }
    catch (...)
    {
      deleteShapesArray(newShapes, cloned);
      throw;
    }
    shapes_ = newShapes;
    size_ = other.size_;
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
      CompositeShape temp(other);
      swap(temp);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      CompositeShape temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  bool CompositeShape::containsAddress(const Shape *ptr) const noexcept
  {
    return hasAddressInRange(shapes_, size_, ptr);
  }

  void CompositeShape::reserve(std::size_t newCapacity)
  {
    if (newCapacity <= capacity_)
    {
      return;
    }
    Shape **newShapes = new Shape *[newCapacity]();
    for (std::size_t i = 0; i < size_; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = newShapes;
    capacity_ = newCapacity;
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
    Shape **newShapes = new Shape *[size_]();
    for (std::size_t i = 0; i < size_; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = newShapes;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  void CompositeShape::insertClones(std::size_t index, Shape *const *items, std::size_t count)
  {
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    if (count == 0)
    {
      return;
    }

    Shape **clones = new Shape *[count]();
    std::size_t created = 0;
    try
    {
      for (; created < count; ++created)
      {
        if (items[created] == nullptr)
        {
          throw std::invalid_argument("Cannot insert null shape");
        }
        clones[created] = items[created]->clone();
      }
      insertOwned(index, clones, count);
      delete[] clones;
    }
    catch (...)
    {
      deleteShapesArray(clones, created);
      throw;
    }
  }

  void CompositeShape::insertOwned(std::size_t index, Shape **items, std::size_t count)
  {
    if (index > size_)
    {
      throw std::out_of_range("Insertion index is out of range");
    }
    if (count == 0)
    {
      return;
    }

    const std::size_t required = size_ + count;
    if (required > capacity_)
    {
      std::size_t nextCap = (capacity_ == 0) ? 2 : capacity_ + capacity_ / 2 + 1;
      if (nextCap < required)
      {
        nextCap = required;
      }
      reserve(nextCap);
    }

    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i + count - 1] = shapes_[i - 1];
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      shapes_[index + i] = items[i];
    }
    size_ += count;
  }

  std::size_t CompositeShape::mergeClonesAt(std::size_t index, Shape *const *items, std::size_t count)
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    if (count == 0)
    {
      return 0;
    }

    Shape **uniqueClones = new Shape *[count]();
    Shape **seenSources = new Shape *[count]();
    std::size_t uniqueCount = 0;
    std::size_t duplicates = 0;

    try
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        Shape *candidate = items[i];
        if (candidate == nullptr)
        {
          throw std::invalid_argument("Cannot merge null shape");
        }
        if (containsAddress(candidate) || hasAddressInRange(seenSources, uniqueCount, candidate))
        {
          ++duplicates;
        }
        else
        {
          seenSources[uniqueCount] = candidate;
          uniqueClones[uniqueCount] = candidate->clone();
          ++uniqueCount;
        }
      }
      insertOwned(index, uniqueClones, uniqueCount);
      delete[] uniqueClones;
      delete[] seenSources;
      return duplicates;
    }
    catch (...)
    {
      deleteShapesArray(uniqueClones, uniqueCount);
      delete[] seenSources;
      throw;
    }
  }

  std::size_t CompositeShape::mergeOwnedAt(
    std::size_t index, Shape **items, std::size_t count, bool deleteDuplicates)
  {
    if (index > size_)
    {
      throw std::out_of_range("Merge index is out of range");
    }
    if (count == 0)
    {
      return 0;
    }

    Shape **uniqueItems = new Shape *[count]();
    std::size_t uniqueCount = 0;
    std::size_t duplicates = 0;

    try
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        Shape *candidate = items[i];
        if (candidate == nullptr)
        {
          throw std::invalid_argument("Cannot merge null shape");
        }
        if (containsAddress(candidate) || hasAddressInRange(uniqueItems, uniqueCount, candidate))
        {
          ++duplicates;
          if (deleteDuplicates)
          {
            delete candidate;
            items[i] = nullptr;
          }
        }
        else
        {
          uniqueItems[uniqueCount++] = candidate;
        }
      }
      insertOwned(index, uniqueItems, uniqueCount);
      delete[] uniqueItems;
      return duplicates;
    }
    catch (...)
    {
      delete[] uniqueItems;
      throw;
    }
  }

  // --- append (6 overloads) ---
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

  // --- preappend (6 overloads) ---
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

  // --- add (6 overloads) ---
  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    Shape *cloned = shape.clone();
    try
    {
      insertOwned(index, &cloned, 1);
    }
    catch (...)
    {
      delete cloned;
      throw;
    }
  }

  void CompositeShape::add(std::size_t index, Shape *shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    if (index > size_)
    {
      delete shape;
      throw std::out_of_range("Index is out of range");
    }
    if (containsAddress(shape))
    {
      throw std::invalid_argument("Cannot transfer ownership of an already owned pointer");
    }
    try
    {
      insertOwned(index, &shape, 1);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }

  void CompositeShape::add(std::size_t index, const CompositeShape &other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    if (this == &other)
    {
      CompositeShape copy(other);
      insertOwned(index, copy.shapes_, copy.size_);
      copy.size_ = 0;
      return;
    }
    insertClones(index, other.shapes_, other.size_);
  }

  void CompositeShape::add(std::size_t index, CompositeShape &&other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    if (this == &other || other.size_ == 0)
    {
      return;
    }
    insertOwned(index, other.shapes_, other.size_);
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape CompositeShape::add(std::size_t index, const Shape &shape) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    CompositeShape result(*this);
    result.add(index, shape);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t index, const CompositeShape &other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    CompositeShape result(*this);
    result.add(index, other);
    return result;
  }

  // --- merge (6 overloads + 2 parameterless) ---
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

  CompositeShape CompositeShape::merge(const Shape &shape, std::size_t *removed) const
  {
    return mergeAt(size_, shape, removed);
  }

  CompositeShape CompositeShape::merge(const CompositeShape &other, std::size_t *removed) const
  {
    return mergeAt(size_, other, removed);
  }

  // --- premerge (6 overloads) ---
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

  CompositeShape CompositeShape::premerge(const Shape &shape, std::size_t *removed) const
  {
    return mergeAt(0, shape, removed);
  }

  CompositeShape CompositeShape::premerge(const CompositeShape &other, std::size_t *removed) const
  {
    return mergeAt(0, other, removed);
  }

  // --- mergeAt (6 overloads) ---
  std::size_t CompositeShape::mergeAt(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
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
      if (!containsAddress(shape))
      {
        delete shape;
      }
      throw std::out_of_range("Index is out of range");
    }
    if (containsAddress(shape))
    {
      return 1;
    }
    try
    {
      insertOwned(index, &shape, 1);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
    return 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape &other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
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
      throw std::out_of_range("Index is out of range");
    }
    if (this == &other)
    {
      return other.size_;
    }
    if (other.size_ == 0)
    {
      return 0;
    }
    const std::size_t removed = mergeOwnedAt(index, other.shapes_, other.size_, true);
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    return removed;
  }

  CompositeShape CompositeShape::mergeAt(
    std::size_t index, const Shape &shape, std::size_t *removed) const
    {
      if (index > size_)
      {
        throw std::out_of_range("Index is out of range");
      }
      CompositeShape result(*this);
      const std::size_t count = containsAddress(&shape) ? 1 : 0;
      if (count == 0)
      {
        result.add(index, shape);
      }
      if (removed != nullptr)
      {
        *removed = count;
      }
      return result;
    }

    CompositeShape CompositeShape::mergeAt(
      std::size_t index, const CompositeShape &other, std::size_t *removed) const
      {
        if (index > size_)
        {
          throw std::out_of_range("Index is out of range");
        }
        CompositeShape result(*this);
        std::size_t count = 0;
        if (this == &other)
        {
          count = other.size_;
        }
        else
        {
          for (std::size_t i = 0; i < other.size_; ++i)
          {
            if (containsAddress(other.shapes_[i]))
            {
              ++count;
            }
          }
          count += result.mergeClonesAt(index, other.shapes_, other.size_);
        }
        if (removed != nullptr)
        {
          *removed = count;
        }
        return result;
      }

      std::size_t CompositeShape::merge()
      {
        std::size_t writeIdx = 0;
        std::size_t removed = 0;
        for (std::size_t readIdx = 0; readIdx < size_; ++readIdx)
        {
          if (hasAddressInRange(shapes_, writeIdx, shapes_[readIdx]))
          {
            ++removed;
          }
          else
          {
            shapes_[writeIdx++] = shapes_[readIdx];
          }
        }
        size_ = writeIdx;
        return removed;
      }

      CompositeShape CompositeShape::merge(std::size_t *removed) const
      {
        CompositeShape result(*this);
        if (removed != nullptr)
        {
          *removed = 0;
        }
        return result;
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
        return *shapes_[size_ - 1];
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
        return *shapes_[index];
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
          throw std::out_of_range("Cannot dropFirst from empty CompositeShape");
        }
        remove(0);
      }

      void CompositeShape::dropLast()
      {
        if (empty())
        {
          throw std::out_of_range("Cannot dropLast from empty CompositeShape");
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
