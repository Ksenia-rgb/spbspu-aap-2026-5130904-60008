#include "diamond.hpp"
#include "base-types.hpp"
#include <stdexcept>

namespace inashevskiy
{
    constexpr double half = 0.5;

    Diamond::Diamond(double diag_h, double diag_v, const point_t& pos) :
        diag_h_(diag_h),
        diag_v_(diag_v),
        center_(pos)
    {
        if (diag_h <= 0.0 || diag_v <= 0.0)
        {
            throw std::invalid_argument("Diamond diagonals must be positive");
        }
    }

    double Diamond::getArea() const
    {
        return (diag_h_ * diag_v_) * half;
    }

    rectangle_t Diamond::getFrameRect() const
    {
        return { diag_h_, diag_v_, center_ };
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
        if (k <= 0.0)
        {
            throw std::invalid_argument("Scale factor must be positive");
        }
        diag_h_ *= k;
        diag_v_ *= k;
    }

}
