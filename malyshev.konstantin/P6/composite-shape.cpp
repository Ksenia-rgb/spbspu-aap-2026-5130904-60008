#include "composite-shape.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace malyshev
{
  constexpr double divisor_two = 2.0;

  CompositeShape::CompositeShape() noexcept:
    array_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    array_(other.size_ == 0 ? nullptr : new Shape*[other.size_]),
    size_(0)
  {
    try
    {
      for (; size_ < other.size_; ++size_)
      {
        array_[size_] = other.array_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    array_(other.array_),
    size_(other.size_)
  {
    other.array_ = nullptr;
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
      CompositeShape temp(other);

      Shape** const swap_array = array_;
      array_ = temp.array_;
      temp.array_ = swap_array;

      const std::size_t swap_size = size_;
      size_ = temp.size_;
      temp.size_ = swap_size;
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      array_ = other.array_;
      size_ = other.size_;
      other.array_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  double CompositeShape::getArea() const
  {
    double sum = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      sum += array_[i]->getArea();
    }
    const double total_sum = sum;
    return total_sum;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first_rect = array_[0]->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width / divisor_two;
    double max_x = first_rect.pos.x + first_rect.width / divisor_two;
    double min_y = first_rect.pos.y - first_rect.height / divisor_two;
    double max_y = first_rect.pos.y + first_rect.height / divisor_two;

    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t r = array_[i]->getFrameRect();
      min_x = std::min(min_x, r.pos.x - r.width / divisor_two);
      max_x = std::max(max_x, r.pos.x + r.width / divisor_two);
      min_y = std::min(min_y, r.pos.y - r.height / divisor_two);
      max_y = std::max(max_y, r.pos.y + r.height / divisor_two);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / divisor_two, (min_y + max_y) / divisor_two}};
  }

  void CompositeShape::move(point_t position)
  {
    if (!std::isfinite(position.x) || !std::isfinite(position.y))
    {
      throw std::invalid_argument("Coordinates must be finite");
    }
    const point_t center = getFrameRect().pos;
    move(position.x - center.x, position.y - center.y);
  }

  void CompositeShape::move(const double dx, const double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Offsets must be finite");
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      array_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(const double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale must be positive and finite");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t shape_center = array_[i]->getFrameRect().pos;
      array_[i]->move((shape_center.x - center.x) * (k - 1.0), (shape_center.y - center.y) * (k - 1.0));
      array_[i]->scale(k);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::preappend(const Shape* shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape* shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape* shape)
  {
    if (!shape)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    if (index > size_)
    {
      throw std::out_of_range("Index out of bounds");
    }

    Shape** new_array = nullptr;
    try
    {
      new_array = new Shape*[size_ + 1];
      new_array[index] = shape->clone();
    }
    catch (...)
    {
      delete[] new_array;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_array[i] = array_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      new_array[i + 1] = array_[i];
    }

    delete[] array_;
    array_ = new_array;
    ++size_;
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("Container is empty");
    }
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Container is empty");
    }
    return at(size_ - 1);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("Container is empty");
    }
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("Container is empty");
    }
    return at(0);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of bounds");
    }
    return *array_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of bounds");
    }
    return *array_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *array_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *array_[index];
  }

  void CompositeShape::remove(std::size_t index) throw(std::out_of_range)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of bounds for removal");
    }

    Shape** new_array = nullptr;

    if (size_ > 1)
    {
      new_array = new Shape*[size_ - 1];
      for (std::size_t i = 0; i < index; ++i)
      {
        new_array[i] = array_[i];
      }
      for (std::size_t i = index + 1; i < size_; ++i)
      {
        new_array[i - 1] = array_[i];
      }
    }

    delete array_[index];
    delete[] array_;
    array_ = new_array;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range("Container is empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Container is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete array_[i];
    }
    delete[] array_;
    array_ = nullptr;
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

