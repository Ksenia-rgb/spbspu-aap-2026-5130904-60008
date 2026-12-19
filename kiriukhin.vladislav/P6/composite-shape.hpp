#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include <shape.hpp>

namespace kiriukhin {
  class CompositeShape: public Shape {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;
    ~CompositeShape() override = default;

    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(std::size_t index, const Shape & shape);

    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    Shape & get(std::size_t index) noexcept;
    const Shape & get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    using ShapePtr = std::unique_ptr< Shape >;

    std::unique_ptr< ShapePtr[] > shapes_;
    std::size_t size_;

    void checkIndex(std::size_t index) const;
    void erase(std::size_t index) noexcept;
  };
}

#endif
