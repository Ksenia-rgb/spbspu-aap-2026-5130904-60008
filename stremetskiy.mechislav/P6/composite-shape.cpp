#include "composite-shape.hpp"
#include <stdexcept>
#include <algorithm>

namespace stremetskiy
{
  const char *const EMPTY_ERR = "Composite shape is  empty";
  const char *const INDEX_ERR = "Index out of bounds";
  const char *const NULLPTR_ERR = "Shape pointer cannot be null";
  const char *const SCALE_ERR = "Scale coefficient must be positive";

  CompositeShape::CompositeShape() :
    size_(0),
    shapes_(nullptr)
  {
  }

  CompositeShape::CompositeShape(const CompositeShape &other) :
    size_(other.size_),
    shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr)
  {
    size_t i = 0;
    try
    {
      for (i = 0; i < size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      for (size_t j = 0; j < i; ++j)
      {
        delete shapes_[j];
      }
      delete[] shapes_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept :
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
      Shape **newShapes = other.size_ > 0 ? new Shape *[other.size_] : nullptr;
      size_t i = 0;
      try
      {
        for (i = 0; i < other.size_; ++i)
        {
          newShapes[i] = other.shapes_[i]->clone();
        }
      }
      catch (...)
      {
        for (size_t j = 0; j < i; ++j)
        {
          delete newShapes[j];
        }
        delete[] newShapes;
        throw;
      }
      clear();
      size_ = other.size_;
      shapes_ = newShapes;
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      size_ = other.size_;
      shapes_ = other.shapes_;
      other.size_ = 0;
      other.shapes_ = nullptr;
    }
    return *this;
  }

  void CompositeShape::preappend(const Shape *shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape *shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(size_t index, const Shape *shape)
  {
    if (!shape)
    {
      throw std::invalid_argument(NULLPTR_ERR);
    }
    if (index > size_)
    {
      throw std::out_of_range(INDEX_ERR);
    }

    Shape **newShapes = new Shape *[size_ + 1];
    for (size_t i = 0; i < index; ++i)
    {
      newShapes[i] = shapes_[i];
    }

    try
    {
      newShapes[index] = shape->clone();
    }
    catch (...)
    {
      delete[] newShapes;
      throw;
    }

    for (size_t i = index; i < size_; ++i)
    {
      newShapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = newShapes;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    if (empty())
    {
      throw std::logic_error(EMPTY_ERR);
    }
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    if (empty())
    {
      throw std::logic_error(EMPTY_ERR);
    }
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::logic_error(EMPTY_ERR);
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::logic_error(EMPTY_ERR);
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(EMPTY_ERR);
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(EMPTY_ERR);
    }
    return *shapes_[index];
  }

  Shape *CompositeShape::get(size_t index)
  {
    return (index >= size_) ? nullptr : shapes_[index];
  }

  const Shape *CompositeShape::get(size_t index) const
  {
    return (index >= size_) ? nullptr : shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(INDEX_ERR);
    }

    delete shapes_[index];
    if (size_ == 1)
    {
      delete[] shapes_;
      shapes_ = nullptr;
      size_ = 0;
      return;
    }

    Shape **newShapes = new Shape *[size_ - 1];
    for (size_t i = 0; i < index; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    for (size_t i = index + 1; i < size_; ++i)
    {
      newShapes[i - 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = newShapes;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double totalArea = 0.0;
    for (size_t i = 0; i < size_; ++i)
    {
      totalArea += shapes_[i]->getArea();
    }
    return totalArea;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    rectangle_t firstFrame = shapes_[0]->getFrameRect();
    double minX = firstFrame.pos.x - firstFrame.width / 2.0;
    double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
    double minY = firstFrame.pos.y - firstFrame.height / 2.0;
    double maxY = firstFrame.pos.y + firstFrame.height / 2.0;

    for (size_t i = 1; i < size_; ++i)
    {
      rectangle_t frame = shapes_[i]->getFrameRect();
      minX = std::min(minX, frame.pos.x - frame.width / 2.0);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
      minY = std::min(minY, frame.pos.y - frame.height / 2.0);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
    }

    const double comWidth = maxX - minX;
    const double comHeight = maxY - minY;
    const point_t comCenter = {minX + comWidth / 2.0, minY + comHeight / 2.0};

    return {comWidth, comHeight, comCenter};
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::move(const point_t &p)
  {
    const rectangle_t frame = getFrameRect();
    const double dx = p.x - frame.pos.x;
    const double dy = p.y - frame.pos.y;
    move(dx, dy);
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument(SCALE_ERR);
    }
    const rectangle_t frame = getFrameRect();
    const point_t baseCenter = frame.pos;

    for (size_t i = 0; i < size_; ++i)
    {
      const rectangle_t innerFrame = shapes_[i]->getFrameRect();
      const point_t innerCenter = innerFrame.pos;

      double dx = innerCenter.x - baseCenter.x;
      double dy = innerCenter.y - baseCenter.y;

      shapes_[i]->move(dx * (k - 1.0), dy * (k - 1.0));
      shapes_[i]->scale(k);
    }
  }
}
