#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP

#include <cstddef>
#include <memory>

#include "../common/shape.hpp"

namespace grekova
{
  class PolyComposite;

  class Composite
  {
  public:
    using pointer = std::shared_ptr< Shape >;

    Composite();
    Composite(const Composite &other);
    Composite(Composite &&other) noexcept;
    virtual ~Composite();

    Composite &operator=(const Composite &other);
    Composite &operator=(Composite &&other) noexcept;

    void preappend(const Shape &figure);
    void append(const Shape &figure);
    void add(std::size_t position, const Shape &figure);

    Composite preappend(const Shape &figure) const;
    Composite append(const Shape &figure) const;
    Composite add(std::size_t position, const Shape &figure) const;

    void preappend(const Composite &other);
    void append(const Composite &other);
    void add(std::size_t position, const Composite &other);

    void preappend(Composite &&other);
    void append(Composite &&other);
    void add(std::size_t position, Composite &&other);

    Composite preappend(const Composite &other) const;
    Composite append(const Composite &other) const;
    Composite add(std::size_t position, const Composite &other) const;

    Composite preappend(Composite &&other) const;
    Composite append(Composite &&other) const;
    Composite add(std::size_t position, Composite &&other) const;

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;

    /// @throws std::out_of_range Если index >= size().
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();

    void clear();
    std::size_t size() const;
    bool empty() const;

    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const;

    std::size_t merge();
    std::size_t merge() const;

    std::size_t merge(const Shape &figure);
    std::size_t merge(const Shape &figure) const;

    std::size_t merge(const Composite &other);
    std::size_t merge(Composite &&other);
    std::size_t merge(const Composite &other) const;

    std::size_t premerge();
    std::size_t premerge() const;

    std::size_t premerge(const Shape &figure);
    std::size_t premerge(const Shape &figure) const;

    std::size_t premerge(const Composite &other);
    std::size_t premerge(Composite &&other);
    std::size_t premerge(const Composite &other) const;

    std::size_t mergeAt(std::size_t position);
    std::size_t mergeAt(std::size_t position) const;

    std::size_t mergeAt(std::size_t position, const Shape &figure);
    std::size_t mergeAt(std::size_t position, const Shape &figure) const;

    std::size_t mergeAt(std::size_t position, const Composite &other);
    std::size_t mergeAt(std::size_t position, Composite &&other);
    std::size_t mergeAt(std::size_t position, const Composite &other) const;

  private:
    friend class PolyComposite;

    void insertFigure(std::size_t position, const Shape &figure);
    void insertComposite(std::size_t position, const Composite &other) const;
    void insertMovedComposite(std::size_t position, Composite &&other) const;

    Composite withCompositeAt(std::size_t position, const Composite &other) const;
    Composite withMovedCompositeAt(std::size_t position, Composite &&other) const;

    /// @throws std::out_of_range Если index >= size().
    void eraseAt(std::size_t index) const;
    std::size_t mergeWith(std::size_t position, const Composite &other);
    std::size_t moveMergeWith(std::size_t position, Composite &&other);

    double area() const;
    rectangle_t frameRect() const;
    void moveAll(double dx, double dy);
    void scaleAll(double factor);

    void ensureCapacity(std::size_t needed) const;
    void destroy() noexcept;

    mutable std::unique_ptr< pointer[] > figures_;
    mutable std::size_t size_ = 0;
    mutable std::size_t capacity_ = 0;
  };

  class PolyComposite final: public Shape, public Composite
  {
  public:
    PolyComposite() = default;
    PolyComposite(const PolyComposite &) = default;
    PolyComposite &operator=(const PolyComposite &) = default;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape *clone() const override;
  };
}

#endif
