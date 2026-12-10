#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include "../P5/base-types.hpp"

namespace melnikov
{
  class Shapes
  {
  public:
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(double, double) = 0;
    virtual void move(point_t) = 0;
    virtual void scale(double) = 0;
    virtual Shapes *clone() const = 0;
    virtual ~Shapes() = default;
  };

  class Rectangles: public Shapes
  {
  public:
    Rectangles(double, double, point_t);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double, double) override;
    void move(point_t) override;
    void scale(double) override;
    Shapes *clone() const override;

  private:
    rectangle_t data_;
  };

  class Xquares: public Shapes
  {
  public:
    Xquares(double, point_t);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double, double) override;
    void move(point_t) override;
    void scale(double) override;
    Shapes *clone() const override;

  private:
    xquare_t data_;
  };

  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    ~CompositeShape();
    CompositeShape(const CompositeShape &old_shapes);
    CompositeShape(CompositeShape &&old_shapes) noexcept;
    CompositeShape &operator=(const CompositeShape &old_shapes);
    CompositeShape &operator=(CompositeShape &&old_shapes) noexcept;
    void append(const Shapes &shape);
    void preappend(const Shapes &shape);
    void add(std::size_t index, const Shapes &shape);
    Shapes &at(std::size_t index);
    const Shapes &at(std::size_t index) const;
    Shapes &get(std::size_t index) noexcept;
    const Shapes &get(std::size_t index) const noexcept;
    Shapes &first();
    const Shapes &first() const;
    Shapes &last();
    const Shapes &last() const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shapes **data_;
    std::size_t size_;
  };
}
#endif
