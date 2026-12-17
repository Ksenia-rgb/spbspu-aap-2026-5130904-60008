#ifndef XQUARE_HPP
#define XQUARE_HPP
#include "base-types.hpp"
#include "shape.hpp"
namespace kilyan
{
  class Xquare: public Shape
  {
  private:
    double side_;
    point_t center_;
  public:
    Xquare(double side, const point_t& center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  };
}
#endif
