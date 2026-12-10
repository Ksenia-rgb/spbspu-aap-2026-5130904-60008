#include <stdexcept>
#include <string>
#include "composite-shape.hpp"

namespace melnikov
{
  const std::string IND_OUT_OF_RANGE = "Index out of range";

  class Rectangle: public Shape
  {
    Shape *clone() const override
    {
      return new Rectangle(*this);
    }
  };

  class Xquare: public Shape
  {
    Shape *clone() const override
    {
      return new Xquare(*this);
    }
  };

  CompositeShape::CompositeShape() noexcept:
    data_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape &old_shapes):
    data_(old_shapes.size_ == 0 ? nullptr : new Shape *[old_shapes.size_]),
    size_(0)
  {
    try
    {
      for (; size_ < old_shapes.size_; ++size_)
      {
        data_[size_] = old_shapes.data_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&old_shapes) noexcept:
    data_(old_shapes.data_),
    size_(old_shapes.size_)
  {
    old_shapes.data_ = nullptr;
    old_shapes.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &old_shapes)
  {
    if (this != &old_shapes)
    {
      CompositeShape new_shapes(old_shapes);

      Shape **const saved_data = data_;
      data_ = new_shapes.data_;
      new_shapes.data_ = saved_data;

      const std::size_t saved_size = size_;
      size_ = new_shapes.size_;
      new_shapes.size_ = saved_size;
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&old_shapes) noexcept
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

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    Shape **new_shapes = nullptr;

    try
    {
      new_shapes = new Shape *[size_ + 1];

      new_shapes[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = data_[i];
    }

    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = data_[i];
    }

    delete[] data_;
    data_ = new_shapes;
    ++size_;
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[index];
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *data_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *data_[index];
  }

  Shape &CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[0];
  }

  const Shape &CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[0];
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[size_ - 1];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }
    delete data_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      data_[i - 1] = data_[i];
    }
    --size_;
    data_[size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      remove(0);
    }
    else
    {
      remove(size_ - 1);
    }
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
