#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace tirkacheva
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape&);
    CompositeShape(CompositeShape&&) noexcept;
    CompositeShape& operator=(const CompositeShape&);
    CompositeShape& operator=(CompositeShape&&) noexcept;
    ~CompositeShape();

    void add(std::size_t pos, const Shape&);
    void add(std::size_t pos, const CompositeShape&);
    void add(std::size_t pos, CompositeShape&&);
    CompositeShape add(std::size_t pos, const Shape&) const;
    CompositeShape add(std::size_t pos, const CompositeShape&) const;
    CompositeShape add(std::size_t pos, CompositeShape&&) const;

    void append(const Shape&);
    void append(const CompositeShape&);
    void append(CompositeShape&&);
    CompositeShape append(const Shape&) const;
    CompositeShape append(const CompositeShape&) const;
    CompositeShape append(CompositeShape&&) const;

    void preappend(const Shape&);
    void preappend(const CompositeShape&);
    void preappend(CompositeShape&&);
    CompositeShape preappend(const Shape&) const;
    CompositeShape preappend(const CompositeShape&) const;
    CompositeShape preappend(CompositeShape&&) const;

    std::size_t mergeAt(std::size_t pos, const Shape&);
    std::size_t mergeAt(std::size_t pos, const CompositeShape&);
    std::size_t mergeAt(std::size_t pos, CompositeShape&&);
    std::size_t mergeAt(std::size_t pos, const Shape&) const;
    std::size_t mergeAt(std::size_t pos, const CompositeShape&) const;
    std::size_t mergeAt(std::size_t pos, CompositeShape&&) const;

    std::size_t merge(const Shape&);
    std::size_t merge(const CompositeShape&);
    std::size_t merge(CompositeShape&&);
    std::size_t merge(const Shape&) const;
    std::size_t merge(const CompositeShape&) const;
    std::size_t merge(CompositeShape&&) const;

    std::size_t premerge(const Shape&);
    std::size_t premerge(const CompositeShape&);
    std::size_t premerge(CompositeShape&&);
    std::size_t premerge(const Shape&) const;
    std::size_t premerge(const CompositeShape&) const;
    std::size_t premerge(CompositeShape&&) const;

    std::size_t merge();
    std::size_t merge() const;
    std::size_t premerge();
    std::size_t premerge() const;
    std::size_t mergeAt();
    std::size_t mergeAt() const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const noexcept;

  private:
    Shape** data_;
    std::size_t size_;
    std::size_t capacity_;

    void swap(CompositeShape&) noexcept;
    void destroy() noexcept;
    void splice(std::size_t pos, CompositeShape& other);
    bool contains(const Shape*) const noexcept;
    std::size_t removeDuplicates() noexcept;
    std::size_t countDuplicates() const noexcept;
    std::size_t countCommon(const CompositeShape&) const noexcept;
  };
}

#endif
