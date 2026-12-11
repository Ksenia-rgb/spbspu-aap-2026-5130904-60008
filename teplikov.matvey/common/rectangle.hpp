#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace teplikov
{
  class Rectangle: public Shape
  {
  public:
    explicit Rectangle(const rectangle_t &);
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &) override;
    void move(double, double) override;
    void scale(double) override;

  private:
    rectangle_t rect_;
  };
}

#endif
