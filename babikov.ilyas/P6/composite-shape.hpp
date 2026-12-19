#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/shape.hpp"

namespace babikov
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    virtual ~CompositeShape();

    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(Shape* shape, std::size_t index);

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(const Shape& shape, std::size_t index);

    CompositeShape preappend(const Shape& shape) const;
    CompositeShape append(const Shape& shape) const;
    CompositeShape add(const Shape& shape, std::size_t index) const;

    void add(const CompositeShape& other, std::size_t index);
    void add(CompositeShape&& other, std::size_t index);
    CompositeShape add(const CompositeShape& other, std::size_t index) const;
    CompositeShape add(CompositeShape&& other, std::size_t index) const;

    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    std::size_t merge(Shape* shape);
    CompositeShape merge(const Shape& shape) const;
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    CompositeShape merge(const CompositeShape& other) const;
    CompositeShape merge(CompositeShape&& other) const;

    std::size_t premerge(Shape* shape);
    CompositeShape premerge(const Shape& shape) const;
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    CompositeShape premerge(const CompositeShape& other) const;
    CompositeShape premerge(CompositeShape&& other) const;

    std::size_t mergeAt(Shape* shape, std::size_t index);
    CompositeShape mergeAt(const Shape& shape, std::size_t index) const;
    std::size_t mergeAt(const CompositeShape& other, std::size_t index);
    std::size_t mergeAt(CompositeShape&& other, std::size_t index);
    CompositeShape mergeAt(const CompositeShape& other, std::size_t index) const;
    CompositeShape mergeAt(CompositeShape&& other, std::size_t index) const;

    std::size_t merge();
    CompositeShape merge() const;

    std::size_t premerge();
    CompositeShape premerge() const;

    std::size_t mergeAt();
    CompositeShape mergeAt() const;

    Shape& first();
    const Shape& first() const;

    Shape& last();
    const Shape& last() const;

    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_capacity);
    void shrink();

  private:
    Shape** data_;
    std::size_t size_;
    std::size_t capacity_;

    void swap(CompositeShape& other) noexcept;
    bool containsAddress(const Shape* ptr, std::size_t limit) const noexcept;
    bool hasAddressInRange(const Shape* ptr, std::size_t begin, std::size_t end) const noexcept;
    std::size_t deduplicateSelf() noexcept;
    CompositeShape deduplicateCopy() const;
  };
}

#endif
