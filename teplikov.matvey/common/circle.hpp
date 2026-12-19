#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace teplikov
{
  class Circle: public Shape
  {
  public:
    Circle(const point_t &, double);
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &) override;
    void move(double, double) override;
    void scale(double) override;

  private:
    point_t pos_;
    double radius_;
  };
}

#endif
