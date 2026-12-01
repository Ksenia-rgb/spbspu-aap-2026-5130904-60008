#ifndef XQUARE_H
#define XQUARE_H

#include "shape.h"

namespace malyshev
{
  class Xquare : public Shape
  {
    public:
      Xquare(double side, const point_t center);
      double getArea() const override;
      rectangle_t getFrameRect() const override;

      void move(const point_t position) override;
      void move(double dx, double dy) override;
      void scale(double k) override;

    private:
      double side_;
      point_t center_;
  };
}
