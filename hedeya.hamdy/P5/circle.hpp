#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace hedeya
{
  class Circle: public Shape
  {
  public:
    Circle(const point_t& center, double radius);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t center_;
    double radius_;
  };
}

#endif
