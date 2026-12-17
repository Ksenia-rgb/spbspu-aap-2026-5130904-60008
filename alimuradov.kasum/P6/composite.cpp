#include "composite.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>

namespace alimuradov
{
  constexpr double two = 2.0;

  Composite::Composite():
    items_(nullptr),
    size_(0),
    capacity_(0)
  {}

  Composite::Composite(const Composite &other):
    items_(nullptr),
    size_(0),
    capacity_(other.size_)
  {
    if (capacity_ > 0)
    {
      items_ = new Shape *[capacity_];
    }
    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        items_[i] = other.items_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      delete[] items_;
      throw;
    }
  }

  Composite::Composite(Composite &&other) noexcept:
    items_(other.items_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.items_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Composite &Composite::operator=(const Composite &other)
  {
    if (this != &other)
    {
      Composite tmp(other);
      std::swap(items_, tmp.items_);
      std::swap(size_, tmp.size_);
      std::swap(capacity_, tmp.capacity_);
    }
    return *this;
  }

  Composite &Composite::operator=(Composite &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] items_;
      items_ = other.items_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.items_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  Composite::~Composite()
  {
    clear();
    delete[] items_;
  }

  void Composite::growIfNeeded()
  {
    if (size_ < capacity_)
    {
      return;
    }
    reserve(capacity_ == 0 ? 4 : capacity_ * 2);
  }

  void Composite::reserve(std::size_t new_cap)
  {
    if (new_cap <= capacity_)
    {
      return;
    }
    Shape **const new_items = new Shape *[new_cap];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_items[i] = items_[i];
    }
    delete[] items_;
    items_ = new_items;
    capacity_ = new_cap;
  }

  void Composite::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    if (size_ == 0)
    {
      delete[] items_;
      items_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape **const new_items = new Shape *[size_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_items[i] = items_[i];
    }
    delete[] items_;
    items_ = new_items;
    capacity_ = size_;
  }

  std::size_t Composite::capacity() const noexcept
  {
    return capacity_;
  }

  std::size_t Composite::size() const noexcept
  {
    return size_;
  }

  bool Composite::empty() const noexcept
  {
    return size_ == 0;
  }

  void Composite::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete items_[i];
    }
    size_ = 0;
  }

  void Composite::preappend(const Shape &shape)
  {
    add(shape, 0);
  }

  void Composite::append(const Shape &shape)
  {
    add(shape, size_);
  }

  void Composite::add(const Shape &shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Composite::add: index out of range");
    }
    growIfNeeded();
    Shape *const copy = shape.clone();
    for (std::size_t i = size_; i > index; --i)
    {
      items_[i] = items_[i - 1];
    }
    items_[index] = copy;
    ++size_;
  }

  const Shape &Composite::first() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite::first: empty");
    }
    return *items_[0];
  }

  Shape &Composite::first()
  {
    if (empty())
    {
      throw std::out_of_range("Composite::first: empty");
    }
    return *items_[0];
  }

  const Shape &Composite::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite::last: empty");
    }
    return *items_[size_ - 1];
  }

  Shape &Composite::last()
  {
    if (empty())
    {
      throw std::out_of_range("Composite::last: empty");
    }
    return *items_[size_ - 1];
  }

  const Shape &Composite::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite::at: index out of range");
    }
    return *items_[index];
  }

  Shape &Composite::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite::at: index out of range");
    }
    return *items_[index];
  }

  const Shape &Composite::get(std::size_t index) const
  {
    return *items_[index];
  }

  Shape &Composite::get(std::size_t index)
  {
    return *items_[index];
  }

  void Composite::remove(std::size_t index)
  {
    if (index >= size_)
    {
      return;
    }
    delete items_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      items_[i] = items_[i + 1];
    }
    --size_;
  }

  void Composite::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void Composite::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  double Composite::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total += items_[i]->getArea();
    }
    return total;
  }

  rectangle_t Composite::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    const rectangle_t firstRect = items_[0]->getFrameRect();
    double min_x = firstRect.pos.x - firstRect.width / two;
    double max_x = firstRect.pos.x + firstRect.width / two;
    double min_y = firstRect.pos.y - firstRect.height / two;
    double max_y = firstRect.pos.y + firstRect.height / two;
    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t fr = items_[i]->getFrameRect();
      const double left = fr.pos.x - fr.width / two;
      const double right = fr.pos.x + fr.width / two;
      const double bottom = fr.pos.y - fr.height / two;
      const double top = fr.pos.y + fr.height / two;
      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
  }

  void Composite::move(const point_t &pos)
  {
    const rectangle_t fr = getFrameRect();
    move(pos.x - fr.pos.x, pos.y - fr.pos.y);
  }

  void Composite::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      items_[i]->move(dx, dy);
    }
  }

  void Composite::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Composite::scale: k must be positive");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const rectangle_t before = items_[i]->getFrameRect();
      const point_t center_before = before.pos;
      items_[i]->scale(k);
      const rectangle_t after = items_[i]->getFrameRect();
      const point_t target = {center.x + k * (center_before.x - center.x), center.y + k * (center_before.y - center.y)};
      items_[i]->move(target.x - after.pos.x, target.y - after.pos.y);
    }
  }

  Shape *Composite::clone() const
  {
    return new Composite(*this);
  }
}
