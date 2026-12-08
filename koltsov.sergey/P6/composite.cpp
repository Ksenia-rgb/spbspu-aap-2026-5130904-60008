#include "composite.hpp"

#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace
{
  constexpr double HALF = 0.5;
}

koltsov::Composite::Composite():
  figures_(nullptr),
  size_(0)
{}

koltsov::Composite::Composite(const Composite& other):
  figures_(nullptr),
  size_(other.size_)
{
  std::unique_ptr< std::shared_ptr< Shape >[] > copy(new std::shared_ptr< Shape >[size_]);
  for (std::size_t index = 0; index < size_; ++index)
  {
    copy[index] = std::shared_ptr< Shape >(other.figures_[index]->clone());
  }
  figures_ = copy.release();
}

koltsov::Composite::Composite(Composite&& other) noexcept:
  figures_(other.figures_),
  size_(other.size_)
{
  other.figures_ = nullptr;
  other.size_ = 0;
}

koltsov::Composite::~Composite()
{
  delete[] figures_;
}

koltsov::Composite& koltsov::Composite::operator=(const Composite& other)
{
  if (this != &other)
  {
    Composite copy(other);
    *this = std::move(copy);
  }
  return *this;
}

koltsov::Composite& koltsov::Composite::operator=(Composite&& other) noexcept
{
  if (this != &other)
  {
    delete[] figures_;
    figures_ = other.figures_;
    size_ = other.size_;
    other.figures_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

void koltsov::Composite::insertFigure(std::size_t position, const Shape& figure)
{
  if (position > size_)
  {
    throw std::out_of_range("Composite insertion position is out of range");
  }
  if (size_ == std::numeric_limits< std::size_t >::max())
  {
    throw std::length_error("Composite is too large");
  }

  std::shared_ptr< Shape > new_figure(figure.clone());
  std::unique_ptr< std::shared_ptr< Shape >[] > expanded(new std::shared_ptr< Shape >[size_ + 1]);
  for (std::size_t index = 0; index < position; ++index)
  {
    expanded[index] = figures_[index];
  }
  expanded[position] = std::move(new_figure);
  for (std::size_t index = position; index < size_; ++index)
  {
    expanded[index + 1] = figures_[index];
  }

  delete[] figures_;
  figures_ = expanded.release();
  ++size_;
}

void koltsov::Composite::insertComposite(std::size_t position, const Composite& other) const
{
  if (position > size_)
  {
    throw std::out_of_range("Composite insertion position is out of range");
  }
  if (other.size_ > std::numeric_limits< std::size_t >::max() - size_)
  {
    throw std::length_error("Composite is too large");
  }

  const std::size_t NEW_SIZE = size_ + other.size_;
  std::unique_ptr< std::shared_ptr< Shape >[] > expanded(new std::shared_ptr< Shape >[NEW_SIZE]);
  for (std::size_t index = 0; index < position; ++index)
  {
    expanded[index] = figures_[index];
  }
  for (std::size_t index = 0; index < other.size_; ++index)
  {
    expanded[position + index] = other.figures_[index];
  }
  for (std::size_t index = position; index < size_; ++index)
  {
    expanded[other.size_ + index] = figures_[index];
  }

  delete[] figures_;
  figures_ = expanded.release();
  size_ = NEW_SIZE;
}

void koltsov::Composite::insertMovedComposite(std::size_t position, Composite& other) const
{
  insertComposite(position, other);
  if (this != &other)
  {
    other.clear();
  }
}

koltsov::Composite koltsov::Composite::withCompositeAt(std::size_t position, const Composite& other) const
{
  Composite result;
  result.insertComposite(0, *this);
  result.insertComposite(position, other);
  return result;
}

koltsov::Composite koltsov::Composite::withMovedCompositeAt(std::size_t position, Composite& other) const
{
  Composite result;
  result.insertComposite(0, *this);
  result.insertMovedComposite(position, other);
  return result;
}

void koltsov::Composite::preappend(const Shape& figure)
{
  insertFigure(0, figure);
}

void koltsov::Composite::append(const Shape& figure)
{
  insertFigure(size_, figure);
}

void koltsov::Composite::add(std::size_t position, const Shape& figure)
{
  insertFigure(position, figure);
}

void koltsov::Composite::preappend(Composite& other)
{
  insertComposite(0, other);
}

void koltsov::Composite::preappend(const Composite& other)
{
  insertComposite(0, other);
}

void koltsov::Composite::preappend(Composite&& other)
{
  insertMovedComposite(0, other);
}

koltsov::Composite koltsov::Composite::preappend(Composite& other) const
{
  return withCompositeAt(0, other);
}

koltsov::Composite koltsov::Composite::preappend(const Composite& other) const
{
  return withCompositeAt(0, other);
}

koltsov::Composite koltsov::Composite::preappend(Composite&& other) const
{
  return withMovedCompositeAt(0, other);
}

void koltsov::Composite::append(Composite& other)
{
  insertComposite(size_, other);
}

void koltsov::Composite::append(const Composite& other)
{
  insertComposite(size_, other);
}

void koltsov::Composite::append(Composite&& other)
{
  insertMovedComposite(size_, other);
}

koltsov::Composite koltsov::Composite::append(Composite& other) const
{
  return withCompositeAt(size_, other);
}

koltsov::Composite koltsov::Composite::append(const Composite& other) const
{
  return withCompositeAt(size_, other);
}

koltsov::Composite koltsov::Composite::append(Composite&& other) const
{
  return withMovedCompositeAt(size_, other);
}

void koltsov::Composite::add(std::size_t position, Composite& other)
{
  insertComposite(position, other);
}

void koltsov::Composite::add(std::size_t position, const Composite& other)
{
  insertComposite(position, other);
}

void koltsov::Composite::add(std::size_t position, Composite&& other)
{
  insertMovedComposite(position, other);
}

koltsov::Composite koltsov::Composite::add(std::size_t position, Composite& other) const
{
  return withCompositeAt(position, other);
}

koltsov::Composite koltsov::Composite::add(std::size_t position, const Composite& other) const
{
  return withCompositeAt(position, other);
}

koltsov::Composite koltsov::Composite::add(std::size_t position, Composite&& other) const
{
  return withMovedCompositeAt(position, other);
}

koltsov::Shape& koltsov::Composite::first()
{
  return at(0);
}

const koltsov::Shape& koltsov::Composite::first() const
{
  return at(0);
}

koltsov::Shape& koltsov::Composite::last()
{
  if (empty())
  {
    throw std::out_of_range("Composite is empty");
  }
  return *figures_[size_ - 1];
}

const koltsov::Shape& koltsov::Composite::last() const
{
  if (empty())
  {
    throw std::out_of_range("Composite is empty");
  }
  return *figures_[size_ - 1];
}

koltsov::Shape& koltsov::Composite::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Composite index is out of range");
  }
  return *figures_[index];
}

const koltsov::Shape& koltsov::Composite::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Composite index is out of range");
  }
  return *figures_[index];
}

koltsov::Shape& koltsov::Composite::get(std::size_t index)
{
  return at(index);
}

const koltsov::Shape& koltsov::Composite::get(std::size_t index) const
{
  return at(index);
}

void koltsov::Composite::eraseAt(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Composite index is out of range");
  }

  const std::size_t NEW_SIZE = size_ - 1;
  std::unique_ptr< std::shared_ptr< Shape >[] > reduced(
      NEW_SIZE == 0 ? nullptr : new std::shared_ptr< Shape >[NEW_SIZE]);
  for (std::size_t source = 0, target = 0; source < size_; ++source)
  {
    if (source != index)
    {
      reduced[target++] = figures_[source];
    }
  }

  delete[] figures_;
  figures_ = reduced.release();
  size_ = NEW_SIZE;
}

void koltsov::Composite::remove(std::size_t index)
{
  eraseAt(index);
}

void koltsov::Composite::dropFirst()
{
  eraseAt(0);
}

void koltsov::Composite::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Composite is empty");
  }
  eraseAt(size_ - 1);
}

void koltsov::Composite::clear()
{
  delete[] figures_;
  figures_ = nullptr;
  size_ = 0;
}

std::size_t koltsov::Composite::size() const
{
  return size_;
}

bool koltsov::Composite::empty() const
{
  return size_ == 0;
}

std::size_t koltsov::Composite::merge()
{
  return static_cast< const Composite& >(*this).merge();
}

std::size_t koltsov::Composite::merge() const
{
  std::size_t unique_size = 0;
  for (std::size_t index = 0; index < size_; ++index)
  {
    bool seen = false;
    for (std::size_t previous = 0; previous < index; ++previous)
    {
      if (figures_[previous].get() == figures_[index].get())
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

  const std::size_t REMOVED = size_ - unique_size;
  if (REMOVED == 0)
  {
    return 0;
  }

  std::unique_ptr< std::shared_ptr< Shape >[] > unique(new std::shared_ptr< Shape >[unique_size]);
  for (std::size_t index = 0, target = 0; index < size_; ++index)
  {
    bool seen = false;
    for (std::size_t previous = 0; previous < index; ++previous)
    {
      if (figures_[previous].get() == figures_[index].get())
      {
        seen = true;
        break;
      }
    }
    if (!seen)
    {
      unique[target++] = figures_[index];
    }
  }

  delete[] figures_;
  figures_ = unique.release();
  size_ = unique_size;
  return REMOVED;
}

std::size_t koltsov::Composite::mergeWith(std::size_t position, const Composite& other) const
{
  insertComposite(position, other);
  return merge();
}

std::size_t koltsov::Composite::moveMergeWith(std::size_t position, Composite& other) const
{
  insertMovedComposite(position, other);
  return merge();
}

std::size_t koltsov::Composite::merge(Composite& other)
{
  return mergeWith(size_, other);
}

std::size_t koltsov::Composite::merge(const Composite& other)
{
  return mergeWith(size_, other);
}

std::size_t koltsov::Composite::merge(Composite&& other)
{
  return moveMergeWith(size_, other);
}

std::size_t koltsov::Composite::merge(Composite& other) const
{
  return mergeWith(size_, other);
}

std::size_t koltsov::Composite::merge(const Composite& other) const
{
  return mergeWith(size_, other);
}

std::size_t koltsov::Composite::merge(Composite&& other) const
{
  return moveMergeWith(size_, other);
}

std::size_t koltsov::Composite::premerge(Composite& other)
{
  return mergeWith(0, other);
}

std::size_t koltsov::Composite::premerge(const Composite& other)
{
  return mergeWith(0, other);
}

std::size_t koltsov::Composite::premerge(Composite&& other)
{
  return moveMergeWith(0, other);
}

std::size_t koltsov::Composite::premerge(Composite& other) const
{
  return mergeWith(0, other);
}

std::size_t koltsov::Composite::premerge(const Composite& other) const
{
  return mergeWith(0, other);
}

std::size_t koltsov::Composite::premerge(Composite&& other) const
{
  return moveMergeWith(0, other);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite& other)
{
  return mergeWith(position, other);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, const Composite& other)
{
  return mergeWith(position, other);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite&& other)
{
  return moveMergeWith(position, other);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite& other) const
{
  return mergeWith(position, other);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, const Composite& other) const
{
  return mergeWith(position, other);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite&& other) const
{
  return moveMergeWith(position, other);
}

double koltsov::Composite::area() const
{
  double total = 0.0;
  for (std::size_t index = 0; index < size_; ++index)
  {
    total += figures_[index]->getArea();
  }
  return total;
}

koltsov::rectangle_t koltsov::Composite::frameRect() const
{
  if (empty())
  {
    throw std::logic_error("Cannot calculate a frame for an empty composite");
  }

  const rectangle_t FIRST = figures_[0]->getFrameRect();
  double left = FIRST.pos.x - FIRST.width * HALF;
  double right = FIRST.pos.x + FIRST.width * HALF;
  double bottom = FIRST.pos.y - FIRST.height * HALF;
  double top = FIRST.pos.y + FIRST.height * HALF;

  for (std::size_t index = 1; index < size_; ++index)
  {
    const rectangle_t FRAME = figures_[index]->getFrameRect();
    const double CURRENT_LEFT = FRAME.pos.x - FRAME.width * HALF;
    const double CURRENT_RIGHT = FRAME.pos.x + FRAME.width * HALF;
    const double CURRENT_BOTTOM = FRAME.pos.y - FRAME.height * HALF;
    const double CURRENT_TOP = FRAME.pos.y + FRAME.height * HALF;
    if (CURRENT_LEFT < left)
    {
      left = CURRENT_LEFT;
    }
    if (CURRENT_RIGHT > right)
    {
      right = CURRENT_RIGHT;
    }
    if (CURRENT_BOTTOM < bottom)
    {
      bottom = CURRENT_BOTTOM;
    }
    if (CURRENT_TOP > top)
    {
      top = CURRENT_TOP;
    }
  }

  return rectangle_t{right - left, top - bottom, {(left + right) * HALF, (bottom + top) * HALF}};
}

void koltsov::Composite::moveAll(double dx, double dy)
{
  for (std::size_t index = 0; index < size_; ++index)
  {
    figures_[index]->move(dx, dy);
  }
}

void koltsov::Composite::scaleAll(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Scale coefficient must be positive and finite");
  }
  if (empty())
  {
    return;
  }

  const point_t CENTER = frameRect().pos;
  for (std::size_t index = 0; index < size_; ++index)
  {
    const point_t FIGURE_CENTER = figures_[index]->getFrameRect().pos;
    const point_t NEW_CENTER
        = {CENTER.x + k * (FIGURE_CENTER.x - CENTER.x), CENTER.y + k * (FIGURE_CENTER.y - CENTER.y)};
    figures_[index]->move(NEW_CENTER);
    figures_[index]->scale(k);
  }
}

double koltsov::PolyComposite::getArea() const
{
  return area();
}

koltsov::rectangle_t koltsov::PolyComposite::getFrameRect() const
{
  return frameRect();
}

void koltsov::PolyComposite::move(point_t position)
{
  if (empty())
  {
    return;
  }
  const rectangle_t FRAME = frameRect();
  moveAll(position.x - FRAME.pos.x, position.y - FRAME.pos.y);
}

void koltsov::PolyComposite::move(double dx, double dy)
{
  moveAll(dx, dy);
}

void koltsov::PolyComposite::scale(double k)
{
  scaleAll(k);
}

koltsov::Shape* koltsov::PolyComposite::clone() const
{
  return new PolyComposite(*this);
}
