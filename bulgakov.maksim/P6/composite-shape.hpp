#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace bulgakov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    virtual ~CompositeShape();

    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;
    void swap(CompositeShape &other) noexcept;

    void append(const Shape &shape);
    void append(Shape *shape);
    void append(const CompositeShape &other);
    void append(CompositeShape &&other);
    CompositeShape append(const Shape &shape) const;
    CompositeShape append(const CompositeShape &other) const;
    CompositeShape append(CompositeShape &&other) const;

    void preappend(const Shape &shape);
    void preappend(Shape *shape);
    void preappend(const CompositeShape &other);
    void preappend(CompositeShape &&other);
    CompositeShape preappend(const Shape &shape) const;
    CompositeShape preappend(const CompositeShape &other) const;
    CompositeShape preappend(CompositeShape &&other) const;

    void add(std::size_t index, const Shape &shape);
    void add(std::size_t index, Shape *shape);
    void add(std::size_t index, const CompositeShape &other);
    void add(std::size_t index, CompositeShape &&other);
    CompositeShape add(std::size_t index, const Shape &shape) const;
    CompositeShape add(std::size_t index, const CompositeShape &other) const;
    CompositeShape add(std::size_t index, CompositeShape &&other) const;

    std::size_t merge(const Shape &shape);
    std::size_t merge(Shape *shape);
    std::size_t merge(const CompositeShape &other);
    std::size_t merge(CompositeShape &&other);
    CompositeShape merge(const Shape &shape) const;
    CompositeShape merge(Shape *shape) const;
    CompositeShape merge(const CompositeShape &other) const;
    CompositeShape merge(CompositeShape &&other) const;
    std::size_t merge();
    std::size_t merge() const;

    std::size_t premerge(const Shape &shape);
    std::size_t premerge(Shape *shape);
    std::size_t premerge(const CompositeShape &other);
    std::size_t premerge(CompositeShape &&other);
    CompositeShape premerge(const Shape &shape) const;
    CompositeShape premerge(Shape *shape) const;
    CompositeShape premerge(const CompositeShape &other) const;
    CompositeShape premerge(CompositeShape &&other) const;
    std::size_t premerge();
    std::size_t premerge() const;

    std::size_t mergeAt(std::size_t index, const Shape &shape);
    std::size_t mergeAt(std::size_t index, Shape *shape);
    std::size_t mergeAt(std::size_t index, const CompositeShape &other);
    std::size_t mergeAt(std::size_t index, CompositeShape &&other);
    CompositeShape mergeAt(std::size_t index, const Shape &shape) const;
    CompositeShape mergeAt(std::size_t index, Shape *shape) const;
    CompositeShape mergeAt(std::size_t index, const CompositeShape &other) const;
    CompositeShape mergeAt(std::size_t index, CompositeShape &&other) const;
    std::size_t mergeAt();
    std::size_t mergeAt() const;

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &get(std::size_t index) noexcept;
    const Shape &get(std::size_t index) const noexcept;
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const noexcept;

  protected:
    Shape *getPtr(std::size_t index) const noexcept;

  private:
    Shape **shapes_;
    std::size_t size_;
    std::size_t capacity_;

    bool containsAddress(const Shape *shape) const noexcept;
    void reserveForAdditional(std::size_t count);
    void insertClones(std::size_t index, Shape *const *items, std::size_t count);
    void insertOwned(std::size_t index, Shape *const *items, std::size_t count);
    std::size_t mergeClonesAt(std::size_t index, Shape *const *items, std::size_t count);
    std::size_t mergeOwnedAt(std::size_t index, CompositeShape &other);
    CompositeShape mergeClonesAtConst(std::size_t index, const CompositeShape &other) const;
    CompositeShape mergeOwnedAtConst(std::size_t index, CompositeShape &other) const;
  };
}

#endif
