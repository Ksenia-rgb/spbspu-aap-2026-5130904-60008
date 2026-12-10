#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include "../P5/shape.hpp"

namespace melnikov
{
  class Shape
  {
  public:
    virtual Shape *clone() const = 0;
  }

  class Rectangle : public Shape
  {
    Shape *clone() const override;
  };

  class Xquare : public Shape
  {
    Shape *clone() const override;
  };

  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    ~CompositeShape();
    CompositeShape(const CompositeShape &old_shapes);
    CompositeShape(CompositeShape &&old_shapes) noexcept;
    CompositeShape &operator=(const CompositeShape &old_shapes);
    CompositeShape &operator=(CompositeShape &&old_shapes) noexcept;
    void append(const Shape &shape);
    void preappend(const Shape &shape);
    void add(std::size_t index, const Shape &shape);
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index) noexcept;
    const Shape &get(std::size_t index) const noexcept;
    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape **data_;
    std::size_t size_;
  };
}
#endif
