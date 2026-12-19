#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <utility>
#include "../common/shape.hpp"

namespace bakoz
{
  class CompositeShape
  {
  public:
    using merge_result_t = std::pair< CompositeShape, std::size_t >;

    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    virtual ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(Shape* shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(Shape* shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void append(Shape* shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(Shape* shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void add(std::size_t index, Shape* shape);
    void add(std::size_t index, const CompositeShape& other);
    void add(std::size_t index, CompositeShape&& other);
    CompositeShape add(std::size_t index, Shape* shape) const;
    CompositeShape add(std::size_t index, const CompositeShape& other) const;
    CompositeShape add(std::size_t index, CompositeShape&& other) const;

    std::size_t merge();
    merge_result_t merge() const;
    std::size_t merge(Shape* shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    merge_result_t merge(Shape* shape) const;
    merge_result_t merge(const CompositeShape& other) const;
    merge_result_t merge(CompositeShape&& other) const;

    std::size_t premerge(Shape* shape);
    std::size_t premerge();
    merge_result_t premerge() const;
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    merge_result_t premerge(Shape* shape) const;
    merge_result_t premerge(const CompositeShape& other) const;
    merge_result_t premerge(CompositeShape&& other) const;

    std::size_t mergeAt(std::size_t index, Shape* shape);
    std::size_t mergeAt();
    merge_result_t mergeAt() const;
    std::size_t mergeAt(std::size_t index, const CompositeShape& other);
    std::size_t mergeAt(std::size_t index, CompositeShape&& other);
    merge_result_t mergeAt(std::size_t index, Shape* shape) const;
    merge_result_t mergeAt(std::size_t i, const CompositeShape& other) const;
    merge_result_t mergeAt(std::size_t index, CompositeShape&& other) const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    std::size_t capacity() const noexcept;
    void reserve(std::size_t new_capacity);
    void shrink();

    void swap(CompositeShape& other) noexcept;

  private:
    Shape** data_;
    std::size_t size_;
    std::size_t capacity_;

    static Shape** cloneArray(Shape* const* source, std::size_t count, std::size_t cap);
    static void destroyArray(Shape** arr, std::size_t count) noexcept;
    static bool containsAddress(Shape* const* arr, std::size_t count, const Shape* target) noexcept;
    void insertRawArray(std::size_t index, Shape* const* items, std::size_t count);
    std::size_t mergeRawArray(std::size_t index, Shape* const* items, std::size_t count, bool take_ownership);
  };
}

#endif

