#include <stdexcept>
#include <string>
#include <cmath>
#include "composite-shape.hpp"

namespace melnikov
{
  const std::string IND_OUT_OF_RANGE = "Index out of range";
  const std::string INV_WIDTH = "Invalid rectangle width";
  const std::string INV_HEIGHT = "Invalid rectangle height";
  const std::string INV_COORDS = "Invalid coordinates";
  const std::string INV_SCALE_FAC = "Invalid scale factor";
  const std::string INV_SIDE = "Invalid xquare side";

  constexpr double TWO = 2.0;

  Rectangles::Rectangles(double width, double height, point_t center):
    data_{width, height, center}
  {
    if (!std::isfinite(width) || width <= 0.0)
    {
      throw std::invalid_argument(INV_WIDTH);
    }
    if (!std::isfinite(height) || height <= 0.0)
    {
      throw std::invalid_argument(INV_HEIGHT);
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INV_COORDS);
    }
  }

  double Rectangles::getArea() const
  {
    return data_.height * data_.width;
  }

  rectangle_t Rectangles::getFrameRect() const
  {
    return data_;
  }

  void Rectangles::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(INV_COORDS);
    }
    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Rectangles::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INV_COORDS);
    }
    data_.pos = center;
  }

  void Rectangles::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(INV_SCALE_FAC);
    }
    data_.height *= k;
    data_.width *= k;
  }

  Shapes *Rectangles::clone() const
  {
    return new Rectangles(*this);
  }

  Xquares::Xquares(double side, point_t center):
    data_{side, center}
  {
    if (!std::isfinite(side) || side <= 0.0)
    {
      throw std::invalid_argument(INV_SIDE);
    }

    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INV_COORDS);
    }
  }

  double Xquares::getArea() const
  {
    return data_.side * data_.side;
  }

  rectangle_t Xquares::getFrameRect() const
  {
    return rectangle_t{data_.side * std::sqrt(TWO), data_.side * std::sqrt(TWO), data_.pos};
  }

  void Xquares::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument(INV_COORDS);
    }

    data_.pos.x += dx;
    data_.pos.y += dy;
  }

  void Xquares::move(point_t center)
  {
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument(INV_COORDS);
    }

    data_.pos = center;
  }

  void Xquares::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument(INV_SCALE_FAC);
    }

    data_.side *= k;
  }

  Shapes *Xquares::clone() const
  {
    return new Xquares(*this);
  }

  CompositeShape::CompositeShape() noexcept:
    data_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape &old_shapes):
    data_(old_shapes.size_ == 0 ? nullptr : new Shapes *[old_shapes.size_]),
    size_(0)
  {
    try
    {
      for (; size_ < old_shapes.size_; ++size_)
      {
        data_[size_] = old_shapes.data_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&old_shapes) noexcept:
    data_(old_shapes.data_),
    size_(old_shapes.size_)
  {
    old_shapes.data_ = nullptr;
    old_shapes.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &old_shapes)
  {
    if (this != &old_shapes)
    {
      CompositeShape new_shapes(old_shapes);

      Shapes **const saved_data = data_;
      data_ = new_shapes.data_;
      new_shapes.data_ = saved_data;

      const std::size_t saved_size = size_;
      size_ = new_shapes.size_;
      new_shapes.size_ = saved_size;
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&old_shapes) noexcept
  {
    if (this != &old_shapes)
    {
      clear();
      data_ = old_shapes.data_;
      size_ = old_shapes.size_;
      old_shapes.data_ = nullptr;
      old_shapes.size_ = 0;
    }
    return *this;
  }

  void CompositeShape::append(const Shapes &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(const Shapes &shape)
  {
    add(0, shape);
  }

  void CompositeShape::add(std::size_t index, const Shapes &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    Shapes **new_shapes = nullptr;

    try
    {
      new_shapes = new Shapes *[size_ + 1];

      new_shapes[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = data_[i];
    }

    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = data_[i];
    }

    delete[] data_;
    data_ = new_shapes;
    ++size_;
  }

  Shapes &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[index];
  }

  const Shapes &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[index];
  }

  Shapes &CompositeShape::get(std::size_t index) noexcept
  {
    return *data_[index];
  }

  const Shapes &CompositeShape::get(std::size_t index) const noexcept
  {
    return *data_[index];
  }

  Shapes &CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[0];
  }

  const Shapes &CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[0];
  }

  Shapes &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[size_ - 1];
  }

  const Shapes &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }

    return *data_[size_ - 1];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(IND_OUT_OF_RANGE);
    }
    delete data_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      data_[i - 1] = data_[i];
    }
    --size_;
    data_[size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      remove(0);
    }
    else
    {
      remove(size_ - 1);
    }
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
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
