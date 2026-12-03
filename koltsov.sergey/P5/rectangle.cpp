#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

namespace koltsov
{
    constexpr const char* INV_WIDTH = "Width must be positive and finite";
    constexpr const char* INV_HEIGHT = "Height must be positive and finite";
    constexpr const char* INV_COORDS = "Coordinates must be finite";
    constexpr const char* INV_SCALE_FAC = "Scale must be positive and finite";
}

koltsov::Rectangle::Rectangle(double width, double height, point_t center) :
    data_{ width, height, center }
{
    if (!std::isfinite(width) || width <= 0.0) {
        throw std::invalid_argument(INV_WIDTH);
    }

    if (!std::isfinite(height) || height <= 0.0) {
        throw std::invalid_argument(INV_HEIGHT);
    }

    if (!std::isfinite(center.x) || !std::isfinite(center.y)) {
        throw std::invalid_argument(INV_COORDS);
    }
}

double koltsov::Rectangle::getArea() const
{
    return data_.width * data_.height;
}

koltsov::rectangle_t koltsov::Rectangle::getFrameRect() const
{
    return data_;
}

void koltsov::Rectangle::move(point_t position)
{
    if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
        throw std::invalid_argument(INV_COORDS);
    }

    data_.pos = position;
}

void koltsov::Rectangle::move(double dx, double dy)
{
    move(point_t{ data_.pos.x + dx, data_.pos.y + dy });
}

void koltsov::Rectangle::scale(double k, point_t mcentre)
{
    if (!std::isfinite(k) || k <= 0.0) {
        throw std::invalid_argument(INV_SCALE_FAC);
    }

    data_.pos.x = mcentre.x + k * (data_.pos.x - mcentre.x);
    data_.pos.y = mcentre.y + k * (data_.pos.y - mcentre.y);

    data_.width *= k;
    data_.height *= k;
}

