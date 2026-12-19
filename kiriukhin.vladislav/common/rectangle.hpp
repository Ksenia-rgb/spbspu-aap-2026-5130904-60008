#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <shape.hpp>

namespace kiriukhin {
  class Rectangle: public Shape {
  public:
    Rectangle(point_t pos, double width, double height);
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t pos_;
    double width_;
    double height_;
  };
}

#endif
