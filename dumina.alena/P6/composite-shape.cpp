#include "composite-shape.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace dumina
{
  namespace
  {
    const std::string ERROR_INDEX = "CompositeShape: index is out of range";
    const std::string ERROR_EMPTY = "CompositeShape: shape is empty";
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

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range(ERROR_INDEX);
    }
    Shape* copy = shape.clone();
    Shape** newShapes = nullptr;
    try
    {
      newShapes = new Shape*[size_ + 1];
    }
    catch (...)
    {
      delete copy;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    newShapes[index] = copy;
    for (std::size_t i = index; i < size_; ++i)
    {
      newShapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = newShapes;
    ++size_;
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
}
