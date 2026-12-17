#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace inashevskiy
{

    class Square : public Shape
    {
    public:
        Square(double side, const point_t& pos);

        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(const point_t& pos) override;
        void move(double dx, double dy) override;
        void scale(double k) override;

    private:
        double side_;
        point_t center_;
    };

}

#endif
