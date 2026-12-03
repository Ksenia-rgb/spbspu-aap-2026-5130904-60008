#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace koltsov
{
    class Xquare : public Shape {
    public:
        Xquare(double side, point_t pos);

        double getArea() const override;

        rectangle_t getFrameRect() const override;

        void move(point_t position) override;

        void move(double dx, double dy) override;

        void scale(double k, point_t mcentre) override;

    private:
        xquare_t data_;
    };
}

#endif
