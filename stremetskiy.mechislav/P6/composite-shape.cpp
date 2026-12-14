#include "composite-shape.hpp"
#include <stdexcept>
#include <algorithm>

namespace stremetskiy
{
  static const char *emptyerr = "Composite shape is empty ";
  static const char *indexerr = "Index out of bounds";
  static const char *nullptrerr = "Shape pointer cannot be null";
  static const char *scaleerr = "Scale coefficient must be positive ";

  const double TWO = 2.0;

  CompositeShape::CompositeShape():
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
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
      Shape **const new_shapes = other.size_ > 0 ? new Shape *[other.size_] : nullptr;

      size_t i = 0;
      try
      {
        for (i = 0; i < other.size_; ++i)
        {
          new_shapes[i] = other.shapes_[i]->clone();
        }
      }
      catch (...)
      {
        for (size_t j = 0; j < i; ++j)
        {
          delete new_shapes[j];
        }
        delete[] new_shapes;
        throw;
      }
      clear();
      size_ = other.size_;
      shapes_ = new_shapes;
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
      throw std::invalid_argument(nullptrerr);
    }
    if (index > size_)
    {
      throw std::out_of_range(indexerr);
    }

    Shape **const new_shapes = new Shape *[size_ + 1];
    for (size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    try
    {
      new_shapes[index] = shape->clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }

    for (size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    if (empty())
    {
      throw std::logic_error(emptyerr);
    }
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    if (empty())
    {
      throw std::logic_error(emptyerr);
    }
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::logic_error(emptyerr);
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::logic_error(emptyerr);
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(indexerr);
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(indexerr);
    }
    return *shapes_[index];
  }

  Shape & CompositeShape::get(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(indexerr);
    }
    return *shapes_[index];
  }

  const Shape & CompositeShape::get(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(indexerr);
    }
    return *shapes_[index];
  }

  bool CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      return false;
    }

    delete shapes_[index];

    for (size_t i = index; i < size_ - 1; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }

    shapes_[size_ - 1] = nullptr;
    --size_;

    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
    }

    return true;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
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
    double total_area = 0.0;
    for (size_t i = 0; i < size_; ++i)
    {
      total_area += shapes_[i]->getArea();
    }
    return total_area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first_frame = shapes_[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / TWO;
    double max_x = first_frame.pos.x + first_frame.width / TWO;
    double min_y = first_frame.pos.y - first_frame.height / TWO;
    double max_y = first_frame.pos.y + first_frame.height / TWO;

    for (size_t i = 1; i < size_; ++i)
    {
      const rectangle_t frame = shapes_[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / TWO);
      max_x = std::max(max_x, frame.pos.x + frame.width / TWO);
      min_y = std::min(min_y, frame.pos.y - frame.height / TWO);
      max_y = std::max(max_y, frame.pos.y + frame.height / TWO);
    }

    const double com_width = max_x - min_x;
    const double com_height = max_y - min_y;
    const point_t com_center = {min_x + com_width / TWO, min_y + com_height / TWO};

    return {com_width, com_height, com_center};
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
      throw std::invalid_argument(scaleerr);
    }
    const rectangle_t frame = getFrameRect();
    const point_t base_center = frame.pos;

    for (size_t i = 0; i < size_; ++i)
    {
      const rectangle_t old_inner_frame = shapes_[i]->getFrameRect();
      const point_t old_inner_center = old_inner_frame.pos;
      
      shapes_[i]->move(base_center);

      shapes_[i]->scale(k);

      const double target_x = base_center.x + k * (old_inner_center.x - base_center.x);
      const double target_y = base_center.y + k * (old_inner_center.y - base_center.y);

      const rectangle_t new_inner_frame = shapes_[i]->getFrameRect();
      const point_t new_inner_center = new_inner_frame.pos;

      const double correction_dx = target_x - new_inner_center.x;
      const double correction_dy = target_y - new_inner_center.y;
      
      shapes_[i]->move(correction_dx, correction_dy);
    }
  }
}
