#ifndef KOVALEV_P6_COMPOSITE_SHAPE_HPP
#define KOVALEV_P6_COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace kovalev
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(std::size_t index, Shape* shape);

    Shape* first();
    const Shape* first() const;
    Shape* last();
    const Shape* last() const;

    Shape* at(std::size_t index);
    const Shape* at(std::size_t index) const;
    Shape* get(std::size_t index);
    const Shape* get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape** shapes_;
    std::size_t size_;
  };
}

#endif
