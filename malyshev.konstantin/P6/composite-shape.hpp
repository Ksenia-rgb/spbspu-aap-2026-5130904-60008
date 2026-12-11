#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <common/shape.hpp>
#include <cstddef>

namespace malyshev
{
  class CompositeShape : public Shape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    ~CompositeShape() override;

    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

    void preappend(const Shape *shape);
    void append(const Shape *shape);
    void add(std::size_t index, const Shape *shape);

    Shape &last();
    const Shape &last() const;
    Shape &first();
    const Shape &first() const;

    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;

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
    Shape **array_;
    std::size_t size_;
    std::size_t capacity_;

    void ensureCapacity();
  };
}

#endif

