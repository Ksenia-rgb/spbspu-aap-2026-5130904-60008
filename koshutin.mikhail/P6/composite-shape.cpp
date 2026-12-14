#include "composite-shape.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>

namespace koshutin
{
  CompositeShape::CompositeShape() noexcept: size_(0), shapes_(nullptr) {}
  
  CompositeShape::CompositeShape(const CompositeShape &other): 
    size_(0), 
    shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr)
  {
    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }
  
  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    size_(other.size_),
    shapes_(other.shapes_)
  {
    other.size_ = 0;
    other.shapes_ = nullptr;
  }
  
  CompositeShape::~CompositeShape()
  {
    clear();
  }
  
  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      swap(temp);
    }
    return *this;
  }
  
  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(shapes_, other.shapes_);
  }
  
  double CompositeShape::getArea() const
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total_area += shapes_[i]->getArea();
    }
    return total_area;
  }

  rectangle_t CompositeShape::getFrameRect() const 
  {
    if (empty())
    {
      throw std::logic_error("Composite shape is empty");
    }
    
    const double two = 2.0;
    rectangle_t frame = shapes_[0]->getFrameRect();
    double min_x = frame.pos.x - frame.width / two;
    double max_x = frame.pos.x + frame.width / two;
    double min_y = frame.pos.y - frame.height / two;
    double max_y = frame.pos.y + frame.height / two;
    
    for (std::size_t i = 1; i < size_; ++i)
    {
      frame = shapes_[i]->getFrameRect();
      const double f_min_x = frame.pos.x - frame.width / two;
      const double f_max_x = frame.pos.x + frame.width / two;
      const double f_min_y = frame.pos.y - frame.height / two;
      const double f_max_y = frame.pos.y + frame.height / two;
      
      min_x = (min_x < f_min_x) ? min_x : f_min_x;
      max_x = (max_x > f_max_x) ? max_x : f_max_x;
      min_y = (min_y < f_min_y) ? min_y : f_min_y;
      max_y = (max_y > f_max_y) ? max_y : f_max_y;
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y +max_y) / two}};
  }
  
  void CompositeShape::move(point_t pos)
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid target position");
    }
    const point_t current_centre = getFrameRect().pos;
    move(pos.x - current_centre.x, pos.y - current_centre.y);
  }
  
  void CompositeShape::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid shift values");
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    if (empty())
    {
      return;
    }
    const point_t centre = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const rectangle_t before = shapes_[i]->getFrameRect();
      shapes_[i]->move(centre);
      const rectangle_t at_centre = shapes_[i]->getFrameRect();
      const double dx = before.pos.x - at_centre.pos.x;
      const double dy = before.pos.y - at_centre.pos.y;
      
      shapes_[i]->scale(k);
      shapes_[i]->move(dx * k, dy * k);
    }
  }
  
  Shape *CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
  
  void CompositeShape::add(const Shape &shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }
    Shape **new_shapes = new Shape *[size_ + 1];
    Shape *cloned = nullptr;
    try
    {
      cloned = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = cloned;
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(shape, size_);
  }
  
  void CompositeShape::preappend(const Shape &shape)
  {
    add(shape, 0);
  }
  
  Shape &CompositeShape::first()
  {
    return at(0);
  }
  
  const Shape &CompositeShape::first() const
  {
    return at(0);
  }
  
  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("Composite Shape is empty");
    }
    return *shapes_[size_ - 1];
  }
  
  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite Shape is empty");
    }
    return *shapes_[size_ - 1];
  }
  
  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }
  
  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }
  
  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }
  
  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }
  
  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    if (size_ == 1)
    {
      clear();
      return;
    }
    Shape **new_shapes = new Shape *[size_ - 1];
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index + 1 ; i < size_; ++i)
    {
      new_shapes[i - 1] = shapes_[i];
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = new_shapes;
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
      throw std::out_of_range("Composite Shape is empty");
    }
    remove(size_ - 1);
  }
  
  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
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
  
  
  
