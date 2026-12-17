#include <stdexcept>
#include <utility>

#include "composite-shape.hpp"
namespace kilyan
{
  void CompositeShape::releaseBuffer(Shape** buffer, std::size_t count) noexcept
  {
    if (buffer == nullptr)
    {
      return;
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      delete buffer[i];
    }
    delete[] buffer;
  }

  CompositeShape::CompositeShape() noexcept:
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
    Shape** const buffer = new Shape*[other.size_];
    std::size_t copied = 0;
    try
    {
      for (; copied < other.size_; ++copied)
      {
        buffer[copied] = other.shapes_[copied]->clone();
      }
    }
    catch (...)
    {
      releaseBuffer(buffer, copied);
      throw;
    }
    shapes_ = buffer;
    size_ = other.size_;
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
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      CompositeShape moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }
    Shape* const copy = shape.clone();
    Shape** next_shapes = nullptr;
    try
    {
      next_shapes = new Shape*[size_ + 1];
    }
    catch (...)
    {
      delete copy;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      next_shapes[i] = shapes_[i];
    }
    next_shapes[index] = copy;
    for (std::size_t i = index; i < size_; ++i)
    {
      next_shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = next_shapes;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }
    if (size_ == 1)
    {
      clear();
      return;
    }
    Shape** const next_shapes = new Shape*[size_ - 1];
    for (std::size_t i = 0; i < index; ++i)
    {
      next_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      next_shapes[i - 1] = shapes_[i];
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = next_shapes;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    releaseBuffer(shapes_, size_);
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
