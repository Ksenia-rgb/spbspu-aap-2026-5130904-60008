#include "base-types.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "square.hpp"
#include "diamond.hpp"

#include <cstddef>
#include <math.h>

#include <exception>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cctype>

using namespace kovalenko;

void printInfo(Shape** shapes, std::size_t count, const char* title)
{
    std::cout << title << "\n";
    double totalArea = 0.0;

    double minX = 0, maxX = 0, minY = 0, maxY = 0;
    if (count > 0) {
        rectangle_t const firstRect = shapes[0]->getFrameRect();
        minX = firstRect.pos.x - firstRect.width / 2.0;
        maxX = firstRect.pos.x + firstRect.width / 2.0;
        minY = firstRect.pos.y - firstRect.height / 2.0;
        maxY = firstRect.pos.y + firstRect.height / 2.0;
    }

    for (std::size_t i = 0; i < count; ++i) {
        double const area = shapes[i]->getArea();
        totalArea += area;

        rectangle_t const rect = shapes[i]->getFrameRect();

        std::cout << i + 1 << ": area=" << area << " frame=(" << rect.width << ", " << rect.height << ", " << rect.pos.x
        << ", " << rect.pos.y << ")\n";

        double const left = rect.pos.x - rect.width / 2.0;
        double const right = rect.pos.x + rect.width / 2.0;
        double const bottom = rect.pos.y - rect.height / 2.0;
        double const top = rect.pos.y + rect.height / 2.0;

        if (left < minX) {
            minX = left;
        }
        if (right > maxX) {
            maxX = right;
        }
        if (bottom < minY) {
            minY = bottom;
        }
        if (top > maxY) {
            maxY = top;
        }
    }

    std::cout << "TOTAL area=" << totalArea << " frame=(" << (maxX - minX) << ", " << (maxY - minY) << ", "
    << ((minX + maxX) / 2.0) << ", " << ((minY + maxY) / 2.0) << ")\n\n";
}

void scaleFigures(Shape** shapes, std::size_t count, const point_t& pivot, double k)
{
    for (std::size_t i = 0; i < count; ++i) {
        point_t const center = shapes[i]->getFrameRect().pos;
        point_t newCenter;
        newCenter.x = pivot.x + k * (center.x - pivot.x);
        newCenter.y = pivot.y + k * (center.y - pivot.y);
        shapes[i]->scale(k);
        shapes[i]->move(newCenter);
    }
}

int main()
{
    try {
        Rectangle rect(4.0, 2.0, {2.0, 1.0});
        Square sq(3.0, {0.0, 0.0});
        Diamond dia(4.0, 6.0, {-2.0, -2.0});

        Shape* shapes[] = {&rect, &sq, &dia};
        const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

        std::cout << std::fixed << std::setprecision(2);
        printInfo(shapes, count, "BEFORE");

        point_t pivot;
        double k = NAN;

        std::cout << "Enter pivot point (x y) and scale factor (k): ";
        if (!(std::cin >> pivot.x >> pivot.y >> k)) {
            std::cerr << "ERROR: Invalid input format. Expected: x y k\n";
            return 1;
        }

        char tail = 0;
        while (std::cin.get(tail) && tail != '\n') {
            if (!std::isspace(static_cast< unsigned char >(tail))) {
                std::cerr << "ERROR: Unexpected characters after input.\n";
                return 1;
            }
        }

        if (k <= 0.0 || !std::isfinite(k) || !std::isfinite(pivot.x) || !std::isfinite(pivot.y)) {
            std::cerr << "ERROR: Scale factor must be positive and finite. Coordinates must be finite.\n";
            return 1;
        }

        scaleFigures(shapes, count, pivot, k);
        printInfo(shapes, count, "AFTER");

    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
