#ifndef COMPOSITE_SHAPE_CPP
#define COMPOSITE_SHAPE_CPP

#include "composite-shape.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/shape-transform.hpp"

namespace hedeya
{
  namespace
  {
    constexpr double HALF = 0.5;
    constexpr std::size_t INITIAL_CAPACITY = 1;
    constexpr std::size_t CAPACITY_GROWTH_FACTOR = 2;
  }
}

hedeya::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

hedeya::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{
  if (other.size_ == 0)
  {
    return;
  }

  Shape** const new_shapes = new Shape*[other.size_];
  std::size_t copied = 0;
  try
  {
    for (; copied < other.size_; ++copied)
    {
      new_shapes[copied] = other.shapes_[copied]->clone();
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < copied; ++i)
    {
      delete new_shapes[i];
    }
    delete[] new_shapes;
    throw;
  }

  shapes_ = new_shapes;
  size_ = other.size_;
  capacity_ = other.size_;
}

hedeya::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

hedeya::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

hedeya::CompositeShape& hedeya::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

hedeya::CompositeShape& hedeya::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    delete[] shapes_;
    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

void hedeya::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void hedeya::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void hedeya::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Composite shape index is out of range");
  }

  ensureCapacity(size_ + 1);
  Shape* const copy = shape.clone();

  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }

  shapes_[index] = copy;
  ++size_;
}

hedeya::Shape& hedeya::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

const hedeya::Shape& hedeya::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

hedeya::Shape& hedeya::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

const hedeya::Shape& hedeya::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

hedeya::Shape& hedeya::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Composite shape index is out of range");
  }
  return *shapes_[index];
}

const hedeya::Shape& hedeya::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Composite shape index is out of range");
  }
  return *shapes_[index];
}

hedeya::Shape& hedeya::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const hedeya::Shape& hedeya::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void hedeya::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Composite shape index is out of range");
  }

  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;
}

void hedeya::CompositeShape::dropFirst()
{
  if (!empty())
  {
    remove(0);
  }
}

void hedeya::CompositeShape::dropLast()
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void hedeya::CompositeShape::clear()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  size_ = 0;
}

std::size_t hedeya::CompositeShape::size() const noexcept
{
  return size_;
}

bool hedeya::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void hedeya::CompositeShape::reserve(std::size_t capacity)
{
  if (capacity <= capacity_)
  {
    return;
  }

  Shape** const new_shapes = new Shape*[capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = capacity;
}

void hedeya::CompositeShape::shrink()
{
  if (capacity_ == size_)
  {
    return;
  }

  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }

  Shape** const new_shapes = new Shape*[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = size_;
}

std::size_t hedeya::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

double hedeya::CompositeShape::getArea() const
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    total_area += shapes_[i]->getArea();
  }
  return total_area;
}

hedeya::rectangle_t hedeya::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return rectangle_t{0.0, 0.0, {0.0, 0.0}};
  }

  const rectangle_t first_frame = shapes_[0]->getFrameRect();
  double min_x = first_frame.pos.x - first_frame.width * HALF;
  double max_x = first_frame.pos.x + first_frame.width * HALF;
  double min_y = first_frame.pos.y - first_frame.height * HALF;
  double max_y = first_frame.pos.y + first_frame.height * HALF;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t frame = shapes_[i]->getFrameRect();
    min_x = std::min(min_x, frame.pos.x - frame.width * HALF);
    max_x = std::max(max_x, frame.pos.x + frame.width * HALF);
    min_y = std::min(min_y, frame.pos.y - frame.height * HALF);
    max_y = std::max(max_y, frame.pos.y + frame.height * HALF);
  }

  const point_t center{(min_x + max_x) * HALF, (min_y + max_y) * HALF};
  return rectangle_t{max_x - min_x, max_y - min_y, center};
}

void hedeya::CompositeShape::move(const point_t& position)
{
  if (empty())
  {
    return;
  }

  const point_t center = getFrameRect().pos;
  move(position.x - center.x, position.y - center.y);
}

void hedeya::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void hedeya::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Composite shape scale factor must be positive");
  }
  if (empty())
  {
    return;
  }

  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    scaleShape(*shapes_[i], center, factor);
  }
}

hedeya::CompositeShape* hedeya::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void hedeya::CompositeShape::ensureCapacity(std::size_t required)
{
  if (required <= capacity_)
  {
    return;
  }

  std::size_t new_capacity = (capacity_ == 0) ? INITIAL_CAPACITY : capacity_ * CAPACITY_GROWTH_FACTOR;
  while (new_capacity < required)
  {
    new_capacity *= CAPACITY_GROWTH_FACTOR;
  }
  reserve(new_capacity);
}

void hedeya::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

#endif
