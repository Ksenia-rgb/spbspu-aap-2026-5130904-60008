#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP

#include "../common/shape.hpp"

#include <cstddef>
#include <memory>
#include <stdexcept>

namespace koltsov
{
  class PolyComposite;

  class Composite
  {
  public:
    Composite();
    Composite(const Composite& other);
    Composite(Composite&& other) noexcept;
    virtual ~Composite();

    Composite& operator=(const Composite& other);
    Composite& operator=(Composite&& other) noexcept;

    void preappend(const Shape& figure);
    void append(const Shape& figure);
    void add(std::size_t position, const Shape& figure);

    void preappend(Composite& other);
    void preappend(const Composite& other);
    void preappend(Composite&& other);
    Composite preappend(Composite& other) const;
    Composite preappend(const Composite& other) const;
    Composite preappend(Composite&& other) const;

    void append(Composite& other);
    void append(const Composite& other);
    void append(Composite&& other);
    Composite append(Composite& other) const;
    Composite append(const Composite& other) const;
    Composite append(Composite&& other) const;

    void add(std::size_t position, Composite& other);
    void add(std::size_t position, const Composite& other);
    void add(std::size_t position, Composite&& other);
    Composite add(std::size_t position, Composite& other) const;
    Composite add(std::size_t position, const Composite& other) const;
    Composite add(std::size_t position, Composite&& other) const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index)
    {
      if (index >= size())
      {
        throw std::out_of_range("Composite index is out of range");
      }
      eraseAt(index);
    }
    void dropFirst();
    void dropLast();
    void clear();
    std::size_t size() const;
    bool empty() const;

    std::size_t merge();
    std::size_t merge() const;
    std::size_t merge(const Shape& figure);
    std::size_t merge(const Shape& figure) const;
    std::size_t merge(Composite& other);
    std::size_t merge(const Composite& other);
    std::size_t merge(Composite&& other);
    std::size_t merge(Composite& other) const;
    std::size_t merge(const Composite& other) const;
    std::size_t merge(Composite&& other) const;

    std::size_t premerge();
    std::size_t premerge() const;
    std::size_t premerge(const Shape& figure);
    std::size_t premerge(const Shape& figure) const;
    std::size_t premerge(Composite& other);
    std::size_t premerge(const Composite& other);
    std::size_t premerge(Composite&& other);
    std::size_t premerge(Composite& other) const;
    std::size_t premerge(const Composite& other) const;
    std::size_t premerge(Composite&& other) const;

    std::size_t mergeAt();
    std::size_t mergeAt() const;
    std::size_t mergeAt(std::size_t position, const Shape& figure);
    std::size_t mergeAt(std::size_t position, const Shape& figure) const;
    std::size_t mergeAt(std::size_t position, Composite& other);
    std::size_t mergeAt(std::size_t position, const Composite& other);
    std::size_t mergeAt(std::size_t position, Composite&& other);
    std::size_t mergeAt(std::size_t position, Composite& other) const;
    std::size_t mergeAt(std::size_t position, const Composite& other) const;
    std::size_t mergeAt(std::size_t position, Composite&& other) const;

  private:
    friend class PolyComposite;

    void insertFigure(std::size_t position, const Shape& figure);
    void insertComposite(std::size_t position, const Composite& other);
    void insertMovedComposite(std::size_t position, Composite& other);
    Composite withCompositeAt(std::size_t position, const Composite& other) const;
    Composite withMovedCompositeAt(std::size_t position, Composite& other) const;
    void eraseAt(std::size_t index);
    void checkPosition(std::size_t position) const;
    std::size_t countDuplicates(const std::shared_ptr< Shape >* figures, std::size_t count) const;
    std::size_t mergeFigures(std::size_t position, const std::shared_ptr< Shape >* figures, std::size_t count);
    double area() const;
    rectangle_t frameRect() const;
    void moveAll(double dx, double dy);
    void scaleAll(double k);

    std::shared_ptr< Shape >* figures_;
    std::size_t size_;
  };

  class PolyComposite final: public Shape, public Composite
  {
  public:
    PolyComposite() = default;
    PolyComposite(const PolyComposite&) = default;
    PolyComposite(PolyComposite&&) noexcept = default;
    PolyComposite& operator=(const PolyComposite&) = default;
    PolyComposite& operator=(PolyComposite&&) noexcept = default;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  };
}

#endif
