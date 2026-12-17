#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace alimuradov
{
  class Composite : public Shape
  {
  public:
    Composite();
    Composite(const Composite & other);
    Composite(Composite && other) noexcept;
    Composite & operator=(const Composite & other);
    Composite & operator=(Composite && other) noexcept;
    ~Composite() override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape * clone() const override;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(const Shape & shape, std::size_t index);

    const Shape & first() const;
    Shape & first() const;
    const Shape & last() const;
    Shape & last() const;

    const Shape & at(std::size_t index) const;
    Shape & at(std::size_t index) const;

    const Shape & get(std::size_t index) const;
    Shape & get(std::size_t index);

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_cap);
    void shrink();
    std::size_t capacity() const noexcept;

  private:
    Shape ** items_;
    std::size_t size_;
    std::size_t capacity_;

    void growIfNeeded();
  };
}

#endif
