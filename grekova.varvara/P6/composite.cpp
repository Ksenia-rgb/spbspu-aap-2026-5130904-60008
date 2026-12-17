#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

#include "../common/constants.hpp"
#include "composite.hpp"

namespace grekova
{
  Composite::Composite() = default;

  Composite::Composite(const Composite &other):
    figures_(other.size_ ? std::make_unique< pointer[] >(other.size_) : nullptr),
    size_(other.size_),
    capacity_(other.size_)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      figures_[i] = pointer(other.figures_[i]->clone());
    }
  }

  Composite::Composite(Composite &&other) noexcept:
    figures_(std::move(other.figures_)),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Composite::~Composite() = default;

  Composite &Composite::operator=(const Composite &other)
  {
    if (this != &other)
    {
      Composite copy(other);
      *this = std::move(copy);
    }
    return *this;
  }

  Composite &Composite::operator=(Composite &&other) noexcept
  {
    if (this != &other)
    {
      figures_ = std::move(other.figures_);
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void Composite::ensureCapacity(std::size_t needed) const
  {
    if (needed <= capacity_)
    {
      return;
    }

    std::size_t new_cap = capacity_ ? capacity_ * TWO : 4;
    while (new_cap < needed)
    {
      new_cap *= TWO;
    }

    auto new_data = std::make_unique< pointer[] >(new_cap);
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_data[i] = std::move(figures_[i]);
    }

    figures_ = std::move(new_data);
    capacity_ = new_cap;
  }

  void Composite::destroy() noexcept
  {
    figures_.reset();
    size_ = 0;
    capacity_ = 0;
  }

  void Composite::reserve(std::size_t new_capacity)
  {
    if (new_capacity > capacity_)
    {
      ensureCapacity(new_capacity);
    }
  }

  void Composite::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    if (size_ == 0)
    {
      figures_.reset();
      capacity_ = 0;
      return;
    }
    auto new_data = std::make_unique< pointer[] >(size_);
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_data[i] = std::move(figures_[i]);
    }
    figures_ = std::move(new_data);
    capacity_ = size_;
  }

  std::size_t Composite::capacity() const
  {
    return capacity_;
  }

  void Composite::insertFigure(std::size_t position, const Shape &figure)
  {
    if (position > size_)
    {
      throw std::out_of_range("Composite insertion position is out of range");
    }
    pointer new_figure(figure.clone());
    ensureCapacity(size_ + 1);

    for (std::size_t i = size_; i > position; --i)
    {
      figures_[i] = std::move(figures_[i - 1]);
    }

    figures_[position] = std::move(new_figure);
    ++size_;
  }

  void Composite::insertComposite(std::size_t position, const Composite &other) const
  {
    if (position > size_)
    {
      throw std::out_of_range("Composite insertion position is out of range");
    }
    if (other.size_ > std::numeric_limits< std::size_t >::max() - size_)
    {
      throw std::length_error("Composite is too large");
    }

    const std::unique_ptr< pointer[] > copied(new pointer[other.size_]);
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      copied[i] = pointer(other.figures_[i]->clone());
    }

    const std::size_t old_size = size_;
    ensureCapacity(old_size + other.size_);

    for (std::size_t i = old_size; i > position; --i)
    {
      figures_[i + other.size_ - 1] = std::move(figures_[i - 1]);
    }

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      figures_[position + i] = std::move(copied[i]);
    }

    size_ = old_size + other.size_;
  }

  void Composite::insertMovedComposite(std::size_t position, Composite &&other) const
  {
    if (this == &other)
    {
      insertComposite(position, other);
      return;
    }
    if (position > size_)
    {
      throw std::out_of_range("Composite insertion position is out of range");
    }
    if (other.size_ > std::numeric_limits< std::size_t >::max() - size_)
    {
      throw std::length_error("Composite is too large");
    }

    const std::size_t old_size = size_;
    ensureCapacity(old_size + other.size_);

    for (std::size_t i = old_size; i > position; --i)
    {
      figures_[i + other.size_ - 1] = std::move(figures_[i - 1]);
    }

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      figures_[position + i] = std::move(other.figures_[i]);
    }

    size_ = old_size + other.size_;
    other.size_ = 0;
  }

  void Composite::preappend(const Shape &figure)
  {
    insertFigure(0, figure);
  }
  void Composite::append(const Shape &figure)
  {
    insertFigure(size_, figure);
  }
  void Composite::add(std::size_t position, const Shape &figure)
  {
    insertFigure(position, figure);
  }

  Composite Composite::preappend(const Shape &figure) const
  {
    Composite result(*this);
    result.insertFigure(0, figure);
    return result;
  }
  Composite Composite::append(const Shape &figure) const
  {
    Composite result(*this);
    result.insertFigure(result.size_, figure);
    return result;
  }
  Composite Composite::add(std::size_t position, const Shape &figure) const
  {
    Composite result(*this);
    result.insertFigure(position, figure);
    return result;
  }

  void Composite::preappend(const Composite &other)
  {
    insertComposite(0, other);
  }
  void Composite::append(const Composite &other)
  {
    insertComposite(size_, other);
  }
  void Composite::add(std::size_t position, const Composite &other)
  {
    insertComposite(position, other);
  }

  void Composite::preappend(Composite &&other)
  {
    insertMovedComposite(0, std::move(other));
  }
  void Composite::append(Composite &&other)
  {
    insertMovedComposite(size_, std::move(other));
  }
  void Composite::add(std::size_t position, Composite &&other)
  {
    insertMovedComposite(position, std::move(other));
  }

  Composite Composite::preappend(const Composite &other) const
  {
    Composite result(*this);
    result.insertComposite(0, other);
    return result;
  }
  Composite Composite::append(const Composite &other) const
  {
    Composite result(*this);
    result.insertComposite(result.size_, other);
    return result;
  }
  Composite Composite::add(std::size_t position, const Composite &other) const
  {
    Composite result(*this);
    result.insertComposite(position, other);
    return result;
  }

  Composite Composite::preappend(Composite &&other) const
  {
    Composite result(*this);
    result.insertMovedComposite(0, std::move(other));
    return result;
  }
  Composite Composite::append(Composite &&other) const
  {
    Composite result(*this);
    result.insertMovedComposite(result.size_, std::move(other));
    return result;
  }
  Composite Composite::add(std::size_t position, Composite &&other) const
  {
    Composite result(*this);
    result.insertMovedComposite(position, std::move(other));
    return result;
  }

  Shape &Composite::first()
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return *figures_[0];
  }
  const Shape &Composite::first() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return *figures_[0];
  }

  Shape &Composite::last()
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return *figures_[size_ - 1];
  }
  const Shape &Composite::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return *figures_[size_ - 1];
  }

  Shape &Composite::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite index is out of range");
    }
    return *figures_[index];
  }
  const Shape &Composite::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite index is out of range");
    }
    return *figures_[index];
  }

  Shape &Composite::get(std::size_t index)
  {
    return at(index);
  }
  const Shape &Composite::get(std::size_t index) const
  {
    return at(index);
  }

  void Composite::eraseAt(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite index is out of range");
    }

    for (std::size_t i = index; i < size_ - 1; ++i)
    {
      figures_[i] = std::move(figures_[i + 1]);
    }
    figures_[size_ - 1].reset();
    --size_;
  }

  void Composite::remove(std::size_t index)
  {
    eraseAt(index);
  }
  void Composite::dropFirst()
  {
    eraseAt(0);
  }
  void Composite::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    eraseAt(size_ - 1);
  }

  void Composite::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      figures_[i].reset();
    }
    size_ = 0;
  }

  std::size_t Composite::size() const
  {
    return size_;
  }
  bool Composite::empty() const
  {
    return size_ == 0;
  }

  std::size_t Composite::merge()
  {
    return static_cast< const Composite & >(*this).merge();
  }

  std::size_t Composite::merge() const
  {
    if (size_ == 0)
    {
      return 0;
    }

    std::size_t unique_size = 0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      bool seen = false;
      for (std::size_t j = 0; j < i; ++j)
      {
        if (figures_[j].get() == figures_[i].get())
        {
          seen = true;
          break;
        }
      }
      if (!seen)
      {
        ++unique_size;
      }
    }

    const std::size_t removed = size_ - unique_size;
    if (removed == 0)
    {
      return 0;
    }

    auto unique_arr = std::make_unique< pointer[] >(unique_size);
    std::size_t target = 0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      bool seen = false;
      for (std::size_t j = 0; j < i; ++j)
      {
        if (figures_[j].get() == figures_[i].get())
        {
          seen = true;
          break;
        }
      }
      if (!seen)
      {
        unique_arr[target++] = std::move(figures_[i]);
      }
    }

    figures_ = std::move(unique_arr);
    size_ = unique_size;
    capacity_ = unique_size;
    return removed;
  }

  std::size_t Composite::mergeWith(std::size_t position, const Composite &other)
  {
    insertComposite(position, other);
    return merge();
  }

  std::size_t Composite::moveMergeWith(std::size_t position, Composite &&other)
  {
    insertMovedComposite(position, std::move(other));
    return merge();
  }

  std::size_t Composite::merge(const Shape &figure)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (figures_[i].get() == &figure)
      {
        return 1;
      }
    }
    append(figure);
    return merge();
  }
  std::size_t Composite::merge(const Shape &figure) const
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (figures_[i].get() == &figure)
      {
        return 1;
      }
    }
    Composite copy(*this);
    copy.append(figure);
    return copy.merge();
  }

  std::size_t Composite::merge(const Composite &other)
  {
    return mergeWith(size_, other);
  }
  std::size_t Composite::merge(Composite &&other)
  {
    return moveMergeWith(size_, std::move(other));
  }
  std::size_t Composite::merge(const Composite &other) const
  {
    Composite copy(*this);
    copy.insertComposite(copy.size_, other);
    return copy.merge();
  }

  std::size_t Composite::premerge()
  {
    return static_cast< const Composite & >(*this).merge();
  }
  std::size_t Composite::premerge() const
  {
    return merge();
  }

  std::size_t Composite::premerge(const Shape &figure)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (figures_[i].get() == &figure)
      {
        return 1;
      }
    }
    preappend(figure);
    return merge();
  }
  std::size_t Composite::premerge(const Shape &figure) const
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (figures_[i].get() == &figure)
      {
        return 1;
      }
    }
    Composite copy(*this);
    copy.preappend(figure);
    return copy.merge();
  }

  std::size_t Composite::premerge(const Composite &other)
  {
    return mergeWith(0, other);
  }
  std::size_t Composite::premerge(Composite &&other)
  {
    return moveMergeWith(0, std::move(other));
  }
  std::size_t Composite::premerge(const Composite &other) const
  {
    Composite copy(*this);
    copy.insertComposite(0, other);
    return copy.merge();
  }

  std::size_t Composite::mergeAt(std::size_t position)
  {
    if (position > size_)
    {
      throw std::out_of_range("Composite merge position is out of range");
    }
    return merge();
  }
  std::size_t Composite::mergeAt(std::size_t position) const
  {
    if (position > size_)
    {
      throw std::out_of_range("Composite merge position is out of range");
    }
    return merge();
  }

  std::size_t Composite::mergeAt(std::size_t position, const Shape &figure)
  {
    if (position > size_)
    {
      throw std::out_of_range("Composite merge position is out of range");
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (figures_[i].get() == &figure)
      {
        return 1;
      }
    }
    add(position, figure);
    return merge();
  }
  std::size_t Composite::mergeAt(std::size_t position, const Shape &figure) const
  {
    if (position > size_)
    {
      throw std::out_of_range("Composite merge position is out of range");
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (figures_[i].get() == &figure)
      {
        return 1;
      }
    }
    Composite copy(*this);
    copy.add(position, figure);
    return copy.merge();
  }

  std::size_t Composite::mergeAt(std::size_t position, const Composite &other)
  {
    return mergeWith(position, other);
  }
  std::size_t Composite::mergeAt(std::size_t position, Composite &&other)
  {
    return moveMergeWith(position, std::move(other));
  }
  std::size_t Composite::mergeAt(std::size_t position, const Composite &other) const
  {
    Composite copy(*this);
    copy.insertComposite(position, other);
    return copy.merge();
  }

  rectangle_t Composite::frameRect() const
  {
    if (empty())
    {
      throw std::logic_error("Cannot calculate a frame for an empty composite");
    }

    const rectangle_t FIRST = figures_[0]->getFrameRect();
    double left = FIRST.center.x - FIRST.width / TWO;
    double right = FIRST.center.x + FIRST.width / TWO;
    double bottom = FIRST.center.y - FIRST.height / TWO;
    double top = FIRST.center.y + FIRST.height / TWO;

    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t FRAME = figures_[i]->getFrameRect();
      left = std::min(left, FRAME.center.x - FRAME.width / TWO);
      right = std::max(right, FRAME.center.x + FRAME.width / TWO);
      bottom = std::min(bottom, FRAME.center.y - FRAME.height / TWO);
      top = std::max(top, FRAME.center.y + FRAME.height / TWO);
    }

    return rectangle_t{right - left, top - bottom, {(left + right) / TWO, (bottom + top) / TWO}};
  }

  double Composite::area() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total += figures_[i]->getArea();
    }
    return total;
  }

  void Composite::moveAll(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      figures_[i]->move(dx, dy);
    }
  }

  void Composite::scaleAll(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive and finite");
    }
    if (empty())
    {
      return;
    }

    const point_t CENTER = frameRect().center;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t FIGURE_CENTER = figures_[i]->getFrameRect().center;
      const point_t NEW_CENTER
          = {CENTER.x + factor * (FIGURE_CENTER.x - CENTER.x), CENTER.y + factor * (FIGURE_CENTER.y - CENTER.y)};
      figures_[i]->move(NEW_CENTER);
      figures_[i]->scale(factor);
    }
  }

  double PolyComposite::getArea() const
  {
    return area();
  }
  rectangle_t PolyComposite::getFrameRect() const
  {
    return frameRect();
  }

  void PolyComposite::move(point_t position)
  {
    if (empty())
    {
      return;
    }
    const rectangle_t FRAME = frameRect();
    moveAll(position.x - FRAME.center.x, position.y - FRAME.center.y);
  }

  void PolyComposite::move(double dx, double dy)
  {
    moveAll(dx, dy);
  }
  void PolyComposite::scale(double factor)
  {
    scaleAll(factor);
  }

  Shape *PolyComposite::clone() const
  {
    return new PolyComposite(*this);
  }
}
