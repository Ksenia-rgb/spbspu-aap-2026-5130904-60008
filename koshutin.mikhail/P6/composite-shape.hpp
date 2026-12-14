#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace koshutin
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    ~CompositeShape() override;

    CompositeShape &operator = (const CompositeShape &other);
    CompositeShape &operator = (CompositeShape &&other) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;
    
    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(const Shape &shape, std::size_t index);

    Shape &first();
    const Shape &first() const;
    Shape &get(std::size_t index) noexcept;
    const Shape &get(std::size_t index) const noexcept;
    Shape &last();
    const Shape &last() const;
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
  private:
    std::size_t size_;
    Shape **shapes_;
    
    void swap(CompositeShape &other) noexcept;
  };
}

#endif  
   
