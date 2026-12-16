#include "composite-shape.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

#include "../common/constants.hpp"

namespace dumina
{
  namespace
  {
    const std::string ERROR_INDEX = "CompositeShape: index is out of range";
    const std::string ERROR_EMPTY = "CompositeShape: shape is empty";
    const std::string ERROR_SCALE_FACTOR = "CompositeShape: scale factor must be finite and positive";
    rectangle_t unionFrames(const rectangle_t& first, const rectangle_t& second)
    {
      const double left = std::min(first.pos.x - first.width * HALF_FACTOR, second.pos.x - second.width * HALF_FACTOR);
      const double right = std::max(first.pos.x + first.width * HALF_FACTOR, second.pos.x + second.width * HALF_FACTOR);
      const double bottom
          = std::min(first.pos.y - first.height * HALF_FACTOR, second.pos.y - second.height * HALF_FACTOR);
      const double top = std::max(first.pos.y + first.height * HALF_FACTOR, second.pos.y + second.height * HALF_FACTOR);
      return {right - left, top - bottom, {(left + right) * HALF_FACTOR, (bottom + top) * HALF_FACTOR}};
    }
    void scaleAboutPoint(Shape& shape, const point_t& center, double factor)
    {
      const point_t before = shape.getFrameRect().pos;
      shape.move(center);
      const point_t after = shape.getFrameRect().pos;
      const double dx = after.x - before.x;
      const double dy = after.y - before.y;
      shape.scale(factor);
      shape.move(-dx * factor, -dy * factor);
    }
  }

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }
    shapes_ = new Shape*[other.size_];
    try
    {
      for (; size_ < other.size_; ++size_)
      {
        shapes_[size_] = other.shapes_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }
  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    checkInsertIndex(index);
    insertOwned(index, shape.clone());
  }

  void CompositeShape::add(std::size_t index, const CompositeShape& other)
  {
    checkInsertIndex(index);
    CompositeShape copy(other);
    splice(index, copy);
  }

  void CompositeShape::add(std::size_t index, CompositeShape&& other)
  {
    checkInsertIndex(index);
    if (&other != this)
    {
      splice(index, other);
    }
  }

  CompositeShape CompositeShape::add(std::size_t index, const Shape& shape) const
  {
    CompositeShape result(*this);
    result.add(index, shape);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t index, const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.add(index, other);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t index, CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.add(index, std::move(other));
    return result;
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
  std::size_t CompositeShape::mergeAt(std::size_t index, const Shape& shape)
  {
    checkInsertIndex(index);
    if (contains(&shape))
    {
      return 1;
    }
    add(index, shape);
    return 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
  {
    checkInsertIndex(index);
    CompositeShape fresh;
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (contains(other.shapes_[i]))
      {
        ++duplicates;
      }
      else
      {
        fresh.append(*other.shapes_[i]);
      }
    }
    splice(index, fresh);
    return duplicates;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
  {
    checkInsertIndex(index);
    if (&other == this)
    {
      return size_;
    }
    splice(index, other);
    return 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const Shape& shape) const
  {
    checkInsertIndex(index);
    return contains(&shape) ? 1 : 0;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape& other) const
  {
    checkInsertIndex(index);
    return countDuplicatesOf(other);
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, CompositeShape&& other) const
  {
    checkInsertIndex(index);
    return countDuplicatesOf(other);
  }

  std::size_t CompositeShape::mergeAt()
  {
    return removeOwnDuplicates();
  }

  std::size_t CompositeShape::mergeAt() const
  {
    return countOwnDuplicates();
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

  std::size_t CompositeShape::premerge()
  {
    return removeOwnDuplicates();
  }

  std::size_t CompositeShape::premerge() const
  {
    return countOwnDuplicates();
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

  std::size_t CompositeShape::merge()
  {
    return removeOwnDuplicates();
  }

  std::size_t CompositeShape::merge() const
  {
    return countOwnDuplicates();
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
      throw std::out_of_range(ERROR_EMPTY);
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range(ERROR_EMPTY);
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(ERROR_INDEX);
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(ERROR_INDEX);
    }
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
    if (index >= size_)
    {
      throw std::out_of_range(ERROR_INDEX);
    }
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
    }
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range(ERROR_EMPTY);
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range(ERROR_EMPTY);
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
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

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total += shapes_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t total = shapes_[0]->getFrameRect();
    for (std::size_t i = 1; i < size_; ++i)
    {
      total = unionFrames(total, shapes_[i]->getFrameRect());
    }
    return total;
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scaleAbout(const point_t& center, double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument(ERROR_SCALE_FACTOR);
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      scaleAboutPoint(*shapes_[i], center, factor);
    }
  }
  void CompositeShape::checkInsertIndex(std::size_t index) const
  {
    if (index > size_)
    {
      throw std::out_of_range(ERROR_INDEX);
    }
  }
  void CompositeShape::insertOwned(std::size_t index, Shape* shape)
  {
    Shape** new_shapes = nullptr;
    try
    {
      new_shapes = new Shape*[size_ + 1];
    }
    catch (...)
    {
      delete shape;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = shape;
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }
  void CompositeShape::splice(std::size_t index, CompositeShape& donor)
  {
    if (donor.size_ == 0)
    {
      return;
    }
    Shape** const new_shapes = new Shape*[size_ + donor.size_];
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = 0; i < donor.size_; ++i)
    {
      new_shapes[index + i] = donor.shapes_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + donor.size_] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    size_ += donor.size_;
    delete[] donor.shapes_;
    donor.shapes_ = nullptr;
    donor.size_ = 0;
  }
  bool CompositeShape::contains(const Shape* address) const noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (shapes_[i] == address)
      {
        return true;
      }
    }
    return false;
  }

  std::size_t CompositeShape::countDuplicatesOf(const CompositeShape& other) const noexcept
  {
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (contains(other.shapes_[i]))
      {
        ++duplicates;
      }
    }
    return duplicates;
  }

  std::size_t CompositeShape::countOwnDuplicates() const noexcept
  {
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      for (std::size_t j = 0; j < i; ++j)
      {
        if (shapes_[j] == shapes_[i])
        {
          ++duplicates;
          break;
        }
      }
    }
    return duplicates;
  }
  std::size_t CompositeShape::removeOwnDuplicates() noexcept
  {
    std::size_t kept = 0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      bool seen = false;
      for (std::size_t j = 0; j < kept; ++j)
      {
        if (shapes_[j] == shapes_[i])
        {
          seen = true;
          break;
        }
      }
      if (!seen)
      {
        shapes_[kept++] = shapes_[i];
      }
    }
    const std::size_t removed = size_ - kept;
    size_ = kept;
    return removed;
  }

}
