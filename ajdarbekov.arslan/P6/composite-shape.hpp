#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace ajdarbekov
{

  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    ~CompositeShape();
    CompositeShape(const CompositeShape& old_shapes);
    CompositeShape(CompositeShape&& old_shapes) noexcept;
    CompositeShape& operator=(const CompositeShape& old_shapes);
    CompositeShape& operator=(CompositeShape&& old_shapes) noexcept;
    void append(const Shape& shape);
    void preappend(const Shape& shape);
    void add(std::size_t index, const Shape& shape);
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

  // Throws std::out_of_range if index >= size()
    void remove(std::size_t index);
    // Throws std::out_of_range if empty()
    void dropFirst();
    // Throws std::out_of_range if empty()
    void dropLast();

    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape** data_;
    std::size_t size_;
  };
}
#endif
