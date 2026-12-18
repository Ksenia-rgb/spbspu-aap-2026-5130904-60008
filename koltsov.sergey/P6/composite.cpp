#include "composite.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace koltsov
{
  namespace
  {
    constexpr double HALF = 0.5;

    bool hasAddress(const std::shared_ptr< Shape >* figures, std::size_t count, const Shape* address)
    {
      for (std::size_t index = 0; index < count; ++index)
      {
        if (figures[index].get() == address)
        {
          return true;
        }
      }
      return false;
    }

    struct FigureAddresses
    {
      std::unique_ptr< Shape*[] > addresses;
      std::size_t size = 0;
      std::size_t capacity = 0;

      bool add(Shape* address)
      {
        for (std::size_t index = 0; index < size; ++index)
        {
          if (addresses[index] == address)
          {
            return false;
          }
        }
        if (size == capacity)
        {
          const std::size_t MAX_CAPACITY = std::numeric_limits< std::size_t >::max() / sizeof(Shape*);
          if (capacity == MAX_CAPACITY)
          {
            throw std::length_error("Composite is too large");
          }
          const std::size_t NEW_CAPACITY = capacity == 0 ? 1 : capacity + std::min(capacity, MAX_CAPACITY - capacity);
          std::unique_ptr< Shape*[] > expanded(new Shape*[NEW_CAPACITY]);
          std::copy_n(addresses.get(), size, expanded.get());
          addresses = std::move(expanded);
          capacity = NEW_CAPACITY;
        }
        addresses[size++] = address;
        return true;
      }
    };

    void collectFigureAddresses(Composite& composite, FigureAddresses& visited)
    {
      for (std::size_t index = 0; index < composite.size(); ++index)
      {
        Shape& figure = composite.get(index);
        if (!visited.add(&figure))
        {
          continue;
        }
        if (auto* nested = dynamic_cast< PolyComposite* >(&figure))
        {
          collectFigureAddresses(*nested, visited);
        }
      }
    }

    template< class Operation >
    void transformFigures(Composite& composite, const Operation& transform)
    {
      FigureAddresses visited;
      collectFigureAddresses(composite, visited);
      for (std::size_t index = 0; index < visited.size; ++index)
      {
        Shape& figure = *visited.addresses[index];
        if (dynamic_cast< const PolyComposite* >(&figure) == nullptr)
        {
          transform(figure);
        }
      }
    }
  }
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
  checkPosition(position);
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

void koltsov::Composite::insertComposite(std::size_t position, const Composite& other)
{
  checkPosition(position);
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

void koltsov::Composite::insertMovedComposite(std::size_t position, Composite& other)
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

void koltsov::Composite::eraseAt(std::size_t index)
{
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

void koltsov::Composite::dropFirst()
{
  remove(0);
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
  return mergeFigures(size_, nullptr, 0);
}

std::size_t koltsov::Composite::merge() const
{
  return countDuplicates(nullptr, 0);
}

void koltsov::Composite::checkPosition(std::size_t position) const
{
  if (position > size_)
  {
    throw std::out_of_range("Composite insertion position is out of range");
  }
}

std::size_t koltsov::Composite::countDuplicates(const std::shared_ptr< Shape >* figures, std::size_t count) const
{
  std::size_t removed = 0;
  for (std::size_t index = 0; index < size_; ++index)
  {
    if (hasAddress(figures_, index, figures_[index].get()))
    {
      ++removed;
    }
  }
  for (std::size_t index = 0; index < count; ++index)
  {
    const Shape* const ADDRESS = figures[index].get();
    if (hasAddress(figures_, size_, ADDRESS) || hasAddress(figures, index, ADDRESS))
    {
      ++removed;
    }
  }
  return removed;
}

std::size_t koltsov::Composite::mergeFigures(
    std::size_t position, const std::shared_ptr< Shape >* figures, std::size_t count)
{
  checkPosition(position);
  if (count > std::numeric_limits< std::size_t >::max() - size_)
  {
    throw std::length_error("Composite is too large");
  }
  const std::size_t REMOVED = countDuplicates(figures, count);
  if (REMOVED == 0 && count == 0)
  {
    return REMOVED;
  }

  const std::size_t NEW_SIZE = size_ + count - REMOVED;
  std::unique_ptr< std::shared_ptr< Shape >[] > merged(new std::shared_ptr< Shape >[NEW_SIZE]);
  std::size_t target = 0;
  std::size_t insertion = 0;
  for (std::size_t index = 0; index < size_; ++index)
  {
    if (!hasAddress(merged.get(), target, figures_[index].get()))
    {
      merged[target++] = figures_[index];
      if (index < position)
      {
        ++insertion;
      }
    }
  }

  const std::size_t EXISTING_COUNT = target;
  for (std::size_t index = 0; index < count; ++index)
  {
    if (!hasAddress(merged.get(), target, figures[index].get()))
    {
      merged[target++] = figures[index];
    }
  }
  std::rotate(merged.get() + insertion, merged.get() + EXISTING_COUNT, merged.get() + NEW_SIZE);

  delete[] figures_;
  figures_ = merged.release();
  size_ = NEW_SIZE;
  return REMOVED;
}

std::size_t koltsov::Composite::merge(const Shape& figure)
{
  return mergeAt(size_, figure);
}

std::size_t koltsov::Composite::merge(const Shape& figure) const
{
  return mergeAt(size_, figure);
}

std::size_t koltsov::Composite::merge(Composite& other)
{
  return mergeAt(size_, other);
}

std::size_t koltsov::Composite::merge(const Composite& other)
{
  return mergeAt(size_, other);
}

std::size_t koltsov::Composite::merge(Composite&& other)
{
  return mergeAt(size_, std::move(other));
}

std::size_t koltsov::Composite::merge(Composite& other) const
{
  return mergeAt(size_, other);
}

std::size_t koltsov::Composite::merge(const Composite& other) const
{
  return mergeAt(size_, other);
}

std::size_t koltsov::Composite::merge(Composite&& other) const
{
  return mergeAt(size_, std::move(other));
}

std::size_t koltsov::Composite::premerge()
{
  return merge();
}

std::size_t koltsov::Composite::premerge() const
{
  return merge();
}

std::size_t koltsov::Composite::premerge(const Shape& figure)
{
  return mergeAt(0, figure);
}

std::size_t koltsov::Composite::premerge(const Shape& figure) const
{
  return mergeAt(0, figure);
}

std::size_t koltsov::Composite::premerge(Composite& other)
{
  return mergeAt(0, other);
}

std::size_t koltsov::Composite::premerge(const Composite& other)
{
  return mergeAt(0, other);
}

std::size_t koltsov::Composite::premerge(Composite&& other)
{
  return mergeAt(0, std::move(other));
}

std::size_t koltsov::Composite::premerge(Composite& other) const
{
  return mergeAt(0, other);
}

std::size_t koltsov::Composite::premerge(const Composite& other) const
{
  return mergeAt(0, other);
}

std::size_t koltsov::Composite::premerge(Composite&& other) const
{
  return mergeAt(0, std::move(other));
}

std::size_t koltsov::Composite::mergeAt()
{
  return merge();
}

std::size_t koltsov::Composite::mergeAt() const
{
  return merge();
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, const Shape& figure)
{
  checkPosition(position);
  if (hasAddress(figures_, size_, &figure))
  {
    return 1 + merge();
  }
  const std::shared_ptr< Shape > COPY(figure.clone());
  return mergeFigures(position, &COPY, 1);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, const Shape& figure) const
{
  checkPosition(position);
  return merge() + hasAddress(figures_, size_, &figure);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite& other)
{
  return mergeAt(position, static_cast< const Composite& >(other));
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, const Composite& other)
{
  return mergeFigures(position, other.figures_, other.size_);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite&& other)
{
  const std::size_t REMOVED = mergeAt(position, static_cast< const Composite& >(other));
  if (this != &other)
  {
    other.clear();
  }
  return REMOVED;
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite& other) const
{
  return mergeAt(position, static_cast< const Composite& >(other));
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, const Composite& other) const
{
  checkPosition(position);
  return countDuplicates(other.figures_, other.size_);
}

std::size_t koltsov::Composite::mergeAt(std::size_t position, Composite&& other) const
{
  return mergeAt(position, static_cast< const Composite& >(other));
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
  transformFigures(*this,
      [dx, dy](Shape& figure)
      {
        figure.move(dx, dy);
      });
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
  transformFigures(*this,
      [CENTER, k](Shape& figure)
      {
        const point_t FIGURE_CENTER = figure.getFrameRect().pos;
        const point_t NEW_CENTER
            = {CENTER.x + k * (FIGURE_CENTER.x - CENTER.x), CENTER.y + k * (FIGURE_CENTER.y - CENTER.y)};
        figure.move(NEW_CENTER);
        figure.scale(k);
      });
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
