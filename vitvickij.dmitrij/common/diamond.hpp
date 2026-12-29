#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace vitvickij
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal);

    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t center_;
    double horizontal_diagonal_;
    double vertical_diagonal_;
  };
}

#endif
