#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "circle.hpp"

namespace teplikov
{
  class Bubble: public Shape
  {
  public:
    Bubble(const point_t &, double, const point_t &);
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &) override;
    void move(double, double) override;
    void scale(double) override;

  private:
    Circle circle_;
    point_t pos_;
    point_t offset_;
  };
}

#endif
