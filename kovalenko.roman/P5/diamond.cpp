#include "diamond.hpp"
#include "base-types.hpp"
#include <stdexcept>

namespace kovalenko {

    Diamond::Diamond(double diagH, double diagV, const point_t& pos):
    diagH_(diagH),
    diagV_(diagV),
    center_(pos)
    {
        if (diagH <= 0.0 || diagV <= 0.0) {
            throw std::invalid_argument("Diamond diagonals must be positive");
        }
    }

    double Diamond::getArea() const
    {
        return (diagH_ * diagV_) / 2.0;
    }

    rectangle_t Diamond::getFrameRect() const
    {
        return {diagH_, diagV_, center_};
    }

    void Diamond::move(const point_t& pos)
    {
        center_ = pos;
    }

    void Diamond::move(double dx, double dy)
    {
        center_.x += dx;
        center_.y += dy;
    }

    void Diamond::scale(double k)
    {
        if (k <= 0.0) {
            throw std::invalid_argument("Scale factor must be positive");
        }
        diagH_ *= k;
        diagV_ *= k;
    }

}
