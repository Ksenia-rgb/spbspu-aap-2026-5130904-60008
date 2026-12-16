#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace kovalenko {
  class CompositeShape: public Shape {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(std::size_t pos, Shape* shape);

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

    void reserve(std::size_t new_cap);
    void shrink();
    std::size_t capacity() const noexcept;

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    Shape** shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void swap(CompositeShape& other) noexcept;
    void reallocate(std::size_t new_cap);
    void checkIndex(std::size_t index) const;
  };
}

#endif
