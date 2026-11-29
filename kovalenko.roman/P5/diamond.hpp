#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace kovalenko {

    class Diamond: public Shape {
    public:
        Diamond(double diagH, double diagV, const point_t& pos);

        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(const point_t& pos) override;
        void move(double dx, double dy) override;
        void scale(double k) override;

    private:
        double diagH_, diagV_;
        point_t center_;
    };

}

#endif
