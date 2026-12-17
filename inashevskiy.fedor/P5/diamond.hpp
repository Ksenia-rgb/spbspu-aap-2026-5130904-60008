#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace inashevskiy
{

    class Diamond : public Shape
    {
    public:
        Diamond(double diag_h, double diag_v, const point_t& pos);

        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(const point_t& pos) override;
        void move(double dx, double dy) override;
        void scale(double k) override;

    private:
        double diag_h_, diag_v_;
        point_t center_;
    };

}

#endif
