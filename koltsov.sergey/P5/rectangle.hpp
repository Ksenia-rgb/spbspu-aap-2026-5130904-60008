#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace koltsov
{
    class Rectangle : public Shape {
    public:
        Rectangle(double width, double height, point_t pos);

        double getArea() const override;

        rectangle_t getFrameRect() const override;

        void move(point_t position) override;

        void move(double dx, double dy) override;

        void scale(double k, point_t mcentre) override;

    private:
        rectangle_t data_;
    };
}

#endif
