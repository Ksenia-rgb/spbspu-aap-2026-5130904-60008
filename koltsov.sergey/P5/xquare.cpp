#include "xquare.hpp"

#include <cmath>
#include <stdexcept>

koltsov::Xquare::Xquare(double side, koltsov::point_t center) :
    data_{ side, center }
{
    if (!std::isfinite(side) || side <= 0.0) {
        throw std::invalid_argument("Side must be positive and finite");
    }

    if (!std::isfinite(center.x) || !std::isfinite(center.y)) {
        throw std::invalid_argument("Coordinates must be finite");
    }
}

double koltsov::Xquare::getArea() const
{
    return data_.side * data_.side;
}

koltsov::rectangle_t koltsov::Xquare::getFrameRect() const
{
    const double weight = std::sqrt(
        (std::pow(data_.side, 2) + std::pow(data_.side, 2)) -
        (2 * data_.side * data_.side * (std::sqrt(2.0) / 2.0))
    );

    return koltsov::rectangle_t{ weight, weight, data_.pos };
}

void koltsov::Xquare::move(koltsov::point_t position)
{
    if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
        throw std::invalid_argument("Coordinates must be finite");
    }

    data_.pos = position;
}

void koltsov::Xquare::move(double dx, double dy)
{
    move(koltsov::point_t{ data_.pos.x + dx, data_.pos.y + dy });
}

void koltsov::Xquare::scale(double k, koltsov::point_t mcentre)
{
    if (!std::isfinite(k) || k <= 0.0) {
        throw std::invalid_argument("Scale must be positive and finite");
    }

    data_.pos.x = mcentre.x + k * (data_.pos.x - mcentre.x);
    data_.pos.y = mcentre.y + k * (data_.pos.y - mcentre.y);

    data_.side *= k;
}
