#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace stremetskiy
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    ~CompositeShape();

    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;

    void preappend(const Shape *shape);
    void append(const Shape *shape);
    void add(size_t index, const Shape *shape);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;

    Shape &at(size_t index);
    const Shape &at(size_t index) const;
    Shape &get(size_t index);
    const Shape &get(size_t index) const;

    void dropFirst();
    void dropLast();
    void clear();

    size_t size() const noexcept;
    bool empty() const noexcept;
    bool remove(size_t index);

    double getArea() const;
    rectangle_t getFrameRect() const;
    void move(double dx, double dy);
    void move(const point_t &p);
    void scale(double k);

  private:
    size_t size_;
    Shape **shapes_;
  };
}

#endif
