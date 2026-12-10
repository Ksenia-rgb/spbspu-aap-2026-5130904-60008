#include <stdexcept>

#include "composite-shape.hpp"

namespace ajdarbekov
{
  const char* const EMPTY_COMPOSITE = "CompositeShape is empty";
  const char* const INDEX_OUT_OF_RANGE = "Index is out of range";

  CompositeShape::CompositeShape() noexcept:
    data_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape& old_shapes):
    data_(old_shapes.size_ > 0 ? new Shape*[old_shapes.size_] : nullptr),
    size_(0)
  {
    try
    {
      for (std::size_t i = 0; i < old_shapes.size_; ++i)
      {
        data_[i] = old_shapes.data_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& old_shapes) noexcept:
    data_(old_shapes.data_),
    size_(old_shapes.size_)
  {
    old_shapes.data_ = nullptr;
    old_shapes.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& old_shapes)
  {
    if (this != &old_shapes)
    {
      Shape** const new_data = old_shapes.size_ > 0 ? new Shape*[old_shapes.size_] : nullptr;
      std::size_t copied = 0;
      try
      {
        for (std::size_t i = 0; i < old_shapes.size_; ++i)
        {
          new_data[i] = old_shapes.data_[i]->clone();
          ++copied;
        }
      }
      catch (...)
      {
        for (std::size_t i = 0; i < copied; ++i)
        {
          delete new_data[i];
        }
        delete[] new_data;
        throw;
      }

      clear();
      data_ = new_data;
      size_ = old_shapes.size_;
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& old_shapes) noexcept
  {
    if (this != &old_shapes)
    {
      clear();
      data_ = old_shapes.data_;
      size_ = old_shapes.size_;

      old_shapes.data_ = nullptr;
      old_shapes.size_ = 0;
    }
    return *this;
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range(INDEX_OUT_OF_RANGE);
    }

    Shape** const new_data = new Shape*[size_ + 1];
    try
    {
      new_data[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_data;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_data[i] = data_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      new_data[i + 1] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    ++size_;
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(INDEX_OUT_OF_RANGE);
    }
    return *data_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(INDEX_OUT_OF_RANGE);
    }
    return *data_[index];
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *data_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *data_[index];
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMPOSITE);
    }
    return *data_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMPOSITE);
    }
    return *data_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMPOSITE);
    }
    return *data_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMPOSITE);
    }
    return *data_[size_ - 1];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(INDEX_OUT_OF_RANGE);
    }

    if (size_ == 1)
    {
      clear();
      return;
    }

    Shape** const new_data = new Shape*[size_ - 1];
    delete data_[index];

    for (std::size_t i = 0; i < index; ++i)
    {
      new_data[i] = data_[i];
    }
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      new_data[i - 1] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range(EMPTY_COMPOSITE);
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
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
}
