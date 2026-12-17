#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace savenko {
  class CompositeShape {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape();

    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(const Shape & shape, std::size_t index);

    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;

    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    Shape & get(std::size_t index) noexcept;
    const Shape & get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();

    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void swap(CompositeShape & other) noexcept;

  private:
    Shape ** shapes_;
    std::size_t size_;

    static void destroyShapes(Shape ** shapes, std::size_t count) noexcept;
  };
}

#endif
