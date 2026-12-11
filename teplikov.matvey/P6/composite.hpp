#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include <shape.hpp>

namespace teplikov
{
  class Composite
  {
  public:
    using pointer = std::shared_ptr< Shape >;
    using MergeResult = std::pair< Composite, std::size_t >;
    Composite() = default;
    Composite(const Composite&);
    Composite(Composite&&) noexcept = default;
    Composite& operator=(const Composite&);
    Composite& operator=(Composite&&) noexcept = default;

    void add(std::size_t, const Shape&);
    void append(const Shape&);
    void preappend(const Shape&);
    void add(std::size_t, pointer);
    void append(pointer);
    void preappend(pointer);
    void add(std::size_t, const Composite&);
    void append(const Composite&);
    void preappend(const Composite&);
    void add(std::size_t, Composite&&);
    void append(Composite&&);
    void preappend(Composite&&);
    Composite add(std::size_t, const Composite&) const;
    Composite append(const Composite&) const;
    Composite preappend(const Composite&) const;
    Composite add(std::size_t, Composite&&) const;
    Composite append(Composite&&) const;
    Composite preappend(Composite&&) const;
    Composite add(std::size_t, const Shape&) const;
    Composite append(const Shape&) const;
    Composite preappend(const Shape&) const;
    Composite add(std::size_t, pointer) const;
    Composite append(pointer) const;
    Composite preappend(pointer) const;

    std::size_t merge(const Shape&);
    MergeResult merge(const Shape&) const;
    std::size_t merge(pointer);
    MergeResult merge(pointer) const;
    std::size_t merge(const Composite&);
    MergeResult merge(const Composite&) const;
    std::size_t merge(Composite&&);
    MergeResult merge(Composite&&) const;
    std::size_t merge();
    MergeResult merge() const;

    std::size_t premerge(const Shape&);
    MergeResult premerge(const Shape&) const;
    std::size_t premerge(pointer);
    MergeResult premerge(pointer) const;
    std::size_t premerge(const Composite&);
    MergeResult premerge(const Composite&) const;
    std::size_t premerge(Composite&&);
    MergeResult premerge(Composite&&) const;
    std::size_t premerge();
    MergeResult premerge() const;

    std::size_t mergeAt(std::size_t, const Shape&);
    MergeResult mergeAt(std::size_t, const Shape&) const;
    std::size_t mergeAt(std::size_t, pointer);
    MergeResult mergeAt(std::size_t, pointer) const;
    std::size_t mergeAt(std::size_t, const Composite&);
    MergeResult mergeAt(std::size_t, const Composite&) const;
    std::size_t mergeAt(std::size_t, Composite&&);
    MergeResult mergeAt(std::size_t, Composite&&) const;
    std::size_t mergeAt();
    MergeResult mergeAt() const;

    Shape& at(std::size_t);
    const Shape& at(std::size_t) const;
    Shape& get(std::size_t);
    const Shape& get(std::size_t) const;
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    // Removal throws std::out_of_range for an invalid index or an empty composite.
    void remove(std::size_t);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void reserve(std::size_t);
    void shrink();
    std::size_t capacity() const noexcept;

  private:
    std::vector< pointer > shapes_;

    pointer selectShape(const Shape&) const;
    MergeResult collectUnique(std::size_t, const Composite&) const;
  };
}

#endif
