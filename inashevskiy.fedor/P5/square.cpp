#include "square.hpp"
#include "base-types.hpp"
#include <stdexcept>

namespace inashevskiy
{

    Square::Square(double side, const point_t& pos) :
        side_(side),
        center_(pos)
    {
        if (side <= 0.0)
        {
            throw std::invalid_argument("Square side must be positive");
        }
    }

    double Square::getArea() const
    {
        return side_ * side_;
    }

    rectangle_t Square::getFrameRect() const
    {
        return { side_, side_, center_ };
    }

    void Square::move(const point_t& pos)
    {
        center_ = pos;
    }

    void Square::move(double dx, double dy)
    {
        center_.x += dx;
        center_.y += dy;
    }

    void Square::scale(double k)
    {
        if (k <= 0.0)
        {
            throw std::invalid_argument("Scale factor must be positive");
        }
        side_ *= k;
    }

}
