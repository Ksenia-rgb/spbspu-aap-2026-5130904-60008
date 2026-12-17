#include "composite-shape.hpp"
#include <cmath>
#include <new>
#include <stdexcept>

namespace kovalev
{
  const double MULT = 0.5;
}

kovalev::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

kovalev::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }
  Shape** copy = new Shape*[other.size_];
  std::size_t copied = 0;
  try
  {
    while (copied < other.size_)
    {
      if (other.shapes_[copied] == nullptr)
      {
        throw std::invalid_argument("shape pointer must not be null");
      }
      copy[copied] = other.shapes_[copied]->clone();
      ++copied;
    }
  }
  catch (const std::invalid_argument&)
  {
    for (std::size_t i = 0; i < copied; ++i)
    {
      delete copy[i];
    }
    delete[] copy;
    throw;
  }
  catch (const std::bad_alloc&)
  {
    for (std::size_t i = 0; i < copied; ++i)
    {
      delete copy[i];
    }
    delete[] copy;
    throw;
  }
  shapes_ = copy;
  size_ = other.size_;
}

kovalev::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

kovalev::CompositeShape::~CompositeShape()
{
  clear();
}

kovalev::CompositeShape& kovalev::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    *this = static_cast< CompositeShape&& >(temp);
  }
  return *this;
}

kovalev::CompositeShape& kovalev::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

double kovalev::CompositeShape::getArea() const
{
  const double area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    if (shapes_[i] != nullptr)
    {
      area += shapes_[i]->getArea();
    }
  }
  return area;
}

kovalev::rectangle_t kovalev::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    throw std::logic_error("composite shape is empty");
  }
  const rectangle_t firstRect = shapes_[0]->getFrameRect();
  double left = firstRect.pos.x - firstRect.width * kovalev::MULT;
  double right = firstRect.pos.x + firstRect.width * kovalev::MULT;
  double bottom = firstRect.pos.y - firstRect.height * kovalev::MULT;
  double top = firstRect.pos.y + firstRect.height * kovalev::MULT;
  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t rect = shapes_[i]->getFrameRect();
    const double rectLeft = rect.pos.x - rect.width * kovalev::MULT;
    const double rectRight = rect.pos.x + rect.width * kovalev::MULT;
    const double rectBottom = rect.pos.y - rect.height * kovalev::MULT;
    const double rectTop = rect.pos.y + rect.height * kovalev::MULT;
    if (rectLeft < left)
    {
      left = rectLeft;
    }
    if (rectRight > right)
    {
      right = rectRight;
    }
    if (rectBottom < bottom)
    {
      bottom = rectBottom;
    }
    if (rectTop > top)
    {
      top = rectTop;
    }
  }
  const point_t center = {(left + right) * kovalev::MULT, (bottom + top) * kovalev::MULT};
  return rectangle_t{right - left, top - bottom, center};
}

void kovalev::CompositeShape::move(point_t position)
{
  if (!std::isfinite(position.x) || !std::isfinite(position.y))
  {
    throw std::invalid_argument("position must be finite");
  }
  const point_t center = getFrameRect().pos;
  move(position.x - center.x, position.y - center.y);
}

void kovalev::CompositeShape::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy))
  {
    throw std::invalid_argument("offset must be finite");
  }
  for (std::size_t i = 0; i < size_; ++i)
  {
    if (shapes_[i] != nullptr)
    {
      shapes_[i]->move(dx, dy);
    }
  }
}

void kovalev::CompositeShape::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("scale must be positive and finite");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    const point_t before = shapes_[i]->getFrameRect().pos;
    const point_t target = {
      center.x + k * (before.x - center.x),
      center.y + k * (before.y - center.y)};
    shapes_[i]->scale(k);
    const point_t after = shapes_[i]->getFrameRect().pos;
    shapes_[i]->move(target.x - after.x, target.y - after.y);
  }
}

kovalev::Shape* kovalev::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void kovalev::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void kovalev::CompositeShape::append(Shape* shape)
{
  add(size_, shape);
}

void kovalev::CompositeShape::add(std::size_t index, Shape* shape)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("shape pointer must not be null");
  }
  if (index > size_)
  {
    delete shape;
    throw std::out_of_range("index is out of range");
  }
  Shape** grown = nullptr;
  try
  {
    grown = new Shape*[size_ + 1];
  }
  catch (const std::bad_alloc&)
  {
    delete shape;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    grown[i] = shapes_[i];
  }
  grown[index] = shape;
  for (std::size_t i = index; i < size_; ++i)
  {
    grown[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = grown;
  ++size_;
}
kovalev::Shape* kovalev::CompositeShape::first()
{
  return at(0);
}
const kovalev::Shape* kovalev::CompositeShape::first() const
{
  return at(0);
}
kovalev::Shape* kovalev::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("index is out of range");
  }
  return at(size_ - 1);
}
const kovalev::Shape* kovalev::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("index is out of range");
  }
  return at(size_ - 1);
}
kovalev::Shape* kovalev::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("index is out of range");
  }
  return shapes_[index];
}
const kovalev::Shape* kovalev::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("index is out of range");
  }
  return shapes_[index];
}
kovalev::Shape* kovalev::CompositeShape::get(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("index is out of range");
  }
  return shapes_[index];
}
const kovalev::Shape* kovalev::CompositeShape::get(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("index is out of range");
  }
  return shapes_[index];
}
void kovalev::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("index is out of range");
  }
  const std::size_t newSize = size_ - 1;
  Shape** shrunk = (newSize > 0) ? new Shape*[newSize] : nullptr;
  for (std::size_t i = 0; i < index; ++i)
  {
    shrunk[i] = shapes_[i];
  }
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shrunk[i - 1] = shapes_[i];
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = shrunk;
  size_ = newSize;
}

void kovalev::CompositeShape::dropFirst()
{
  if (!empty())
  {
    remove(0);
  }
}

void kovalev::CompositeShape::dropLast()
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void kovalev::CompositeShape::clear()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t kovalev::CompositeShape::size() const noexcept
{
  return size_;
}
bool kovalev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
