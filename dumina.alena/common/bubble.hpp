#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace dumina
{
  class Bubble: public Shape
  {
  public:
    Bubble(const point_t& circle_center, double radius, const point_t& pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    point_t pos_;
    point_t circle_center_;
    double radius_;
  };

}

#endif
