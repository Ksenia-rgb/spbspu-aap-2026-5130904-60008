#include "rectangle.hpp"
#include "base-types.hpp"
#include <stdexcept>

namespace inashevskiy
{

    Rectangle::Rectangle(double width, double height, const point_t& pos) :
        width_(width),
        height_(height),
        center_(pos)
    {
        if (width <= 0.0 || height <= 0.0)
        {
            throw std::invalid_argument("Rectangle dimensions must be positive");
        }
    }

    double Rectangle::getArea() const
    {
        return width_ * height_;
    }

    rectangle_t Rectangle::getFrameRect() const
    {
        return { width_, height_, center_ };
    }

    void Rectangle::move(const point_t& pos)
    {
        center_ = pos;
    }

    void Rectangle::move(double dx, double dy)
    {
        center_.x += dx;
        center_.y += dy;
    }

    void Rectangle::scale(double k)
    {
        if (k <= 0.0)
        {
            throw std::invalid_argument("Scale factor must be positive");
        }
        width_ *= k;
        height_ *= k;
    }

}
