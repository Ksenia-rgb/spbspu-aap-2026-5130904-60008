#include "composite.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>

namespace alimuradov
{
  constexpr double two = 2.0;

  Composite::Composite() :
    items_(nullptr),
    size_(0),
    capacity_(0)
  {}

  Composite::Composite(const Composite &other) :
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

  Composite::Composite(Composite &&other) noexcept :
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
      const Composite tmp(other);
      *this = std::move(tmp);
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
    for (std::size_t i = size_; i > index; --i)
    {
      items_[i] = items_[i - 1];
    }
    items_[index] = shape.clone();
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

  Shape &
