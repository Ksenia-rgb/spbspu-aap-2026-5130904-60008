#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <shape.hpp>
#include <cstddef>
#include <memory>

namespace vitvickij
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape() override = default;

    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(std::size_t index, const Shape& shape);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;
    bool remove(std::size_t index) noexcept;
    bool dropFirst() noexcept;
    bool dropLast() noexcept;
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    using Item = std::unique_ptr< Shape >;
    std::unique_ptr< Item[] > items_;
    std::size_t count_ = 0;
    void swap(CompositeShape& other) noexcept;
  };
}
#endif
