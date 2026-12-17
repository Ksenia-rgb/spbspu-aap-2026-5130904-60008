#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace hedeya
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void append(const Shape& shape);
    void add(std::size_t index, const Shape& shape);

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    void clear();
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void reserve(std::size_t capacity);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    CompositeShape* clone() const override;

  private:
    Shape** shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void ensureCapacity(std::size_t required);
    void swap(CompositeShape& other) noexcept;
  };
}

#endif
