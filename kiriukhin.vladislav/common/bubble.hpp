#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include <shape.hpp>

namespace kiriukhin {
  class Bubble: public Shape {
  public:
    Bubble(point_t pos, point_t circle, double radius);
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t pos_;
    point_t circle_;
    double radius_;
  };
}

#endif
