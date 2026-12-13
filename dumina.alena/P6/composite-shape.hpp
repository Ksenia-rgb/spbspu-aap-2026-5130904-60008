#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace dumina
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(const Shape& shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(const Shape& shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void append(const Shape& shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(const Shape& shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;
    void add(std::size_t index, const Shape& shape);
    void add(std::size_t index, const CompositeShape& other);
    void add(std::size_t index, CompositeShape&& other);
    CompositeShape add(std::size_t index, const Shape& shape) const;
    CompositeShape add(std::size_t index, const CompositeShape& other) const;
    CompositeShape add(std::size_t index, CompositeShape&& other) const;

    std::size_t premerge(const Shape& shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    std::size_t premerge(const Shape& shape) const;
    std::size_t premerge(const CompositeShape& other) const;
    std::size_t premerge(CompositeShape&& other) const;
    std::size_t premerge();
    std::size_t premerge() const;

    std::size_t merge(const Shape& shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    std::size_t merge(const Shape& shape) const;
    std::size_t merge(const CompositeShape& other) const;
    std::size_t merge(CompositeShape&& other) const;
    std::size_t merge();
    std::size_t merge() const;
    std::size_t mergeAt(std::size_t index, const Shape& shape);
    std::size_t mergeAt(std::size_t index, const CompositeShape& other);
    std::size_t mergeAt(std::size_t index, CompositeShape&& other);
    std::size_t mergeAt(std::size_t index, const Shape& shape) const;
    std::size_t mergeAt(std::size_t index, const CompositeShape& other) const;
    std::size_t mergeAt(std::size_t index, CompositeShape&& other) const;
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
    void swap(CompositeShape& other) noexcept;
    double getArea() const;
    rectangle_t getFrameRect() const;
    void move(double dx, double dy);
    void scaleAbout(const point_t& center, double factor);


  private:
    void checkInsertIndex(std::size_t index) const;
    void insertOwned(std::size_t index, Shape* shape);
    void splice(std::size_t index, CompositeShape& donor);
    bool contains(const Shape* address) const noexcept;
    std::size_t countDuplicatesOf(const CompositeShape& other) const noexcept;
    std::size_t countOwnDuplicates() const noexcept;
    std::size_t removeOwnDuplicates() noexcept;

    Shape** shapes_;
    std::size_t size_;
  };
}

#endif
