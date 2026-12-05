#include "rectangle.hpp"
#include "ring.hpp"
#include "ellipse.hpp"

#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace bulgakov
{
    void requirePositive(double value, const char* message)
    {
        if (!std::isfinite(value) || value <= 0.0)
        {
            throw std::invalid_argument(message);
        }
    }

    void requirePoint(point_t point)
    {
        if (!std::isfinite(point.x) || !std::isfinite(point.y))
        {
            throw std::invalid_argument("Coordinates must be finite");
        }
    }

    rectangle_t getTotalFrame(Shape* shapes[], std::size_t count)
    {
        if (count == 0)
        {
            throw std::invalid_argument("Cannot frame an empty collection");
        }
        const rectangle_t first = shapes[0]->getFrameRect();
        double left = first.pos.x - first.width / 2.0;
        double right = first.pos.x + first.width / 2.0;
        double bottom = first.pos.y - first.height / 2.0;
        double top = first.pos.y + first.height / 2.0;
        for (std::size_t i = 1; i < count; ++i)
        {
            const rectangle_t frame = shapes[i]->getFrameRect();
            const double currentLeft = frame.pos.x - frame.width / 2.0;
            const double currentRight = frame.pos.x + frame.width / 2.0;
            const double currentBottom = frame.pos.y - frame.height / 2.0;
            const double currentTop = frame.pos.y + frame.height / 2.0;
            if (currentLeft < left) { left = currentLeft; }
            if (currentRight > right) { right = currentRight; }
            if (currentBottom < bottom) { bottom = currentBottom; }
            if (currentTop > top) { top = currentTop; }
        }
        return rectangle_t{ right - left, top - bottom,
            point_t{(left + right) / 2.0, (bottom + top) / 2.0} };
    }

    void scaleAbout(Shape& shape, point_t pivot, double k)
    {
        requirePoint(pivot);
        requirePositive(k, "Scale must be positive and finite");

        const point_t before = shape.getFrameRect().pos;
        const point_t target{
          pivot.x + k * (before.x - pivot.x),
          pivot.y + k * (before.y - pivot.y)
        };
        requirePoint(target);

        shape.scale(k);
        const point_t after = shape.getFrameRect().pos;
        shape.move(target.x - after.x, target.y - after.y);
    }

    void scaleAll(Shape* shapes[], std::size_t count, point_t pivot, double k)
    {
        requirePoint(pivot);
        requirePositive(k, "Scale must be positive and finite");
        for (std::size_t i = 0; i < count; ++i)
        {
            scaleAbout(*shapes[i], pivot, k);
        }
    }

    void printFrame(rectangle_t frame)
    {
        std::cout << '(' << frame.width << ", " << frame.height << ", "
            << frame.pos.x << ", " << frame.pos.y << ')';
    }

    void printShapes(Shape* shapes[], std::size_t count)
    {
        double totalArea = 0.0;
        for (std::size_t i = 0; i < count; ++i)
        {
            const double area = shapes[i]->getArea();
            totalArea += area;
            std::cout << i + 1 << ": area=" << area << " frame=";
            printFrame(shapes[i]->getFrameRect());
            std::cout << '\n';
        }
        std::cout << "TOTAL area=" << totalArea << " frame=";
        printFrame(getTotalFrame(shapes, count));
        std::cout << '\n';
    }
}

int main()
{
    try
    {
        bulgakov::Rectangle rectangle(4.0, 2.0, bulgakov::point_t{ 2.0, 1.0 });
        bulgakov::Ring ring(5.0, 3.0, bulgakov::point_t{ 0.0, 0.0 });
        bulgakov::Ellipse ellipse(3.0, 2.0, bulgakov::point_t{ -2.0, -1.0 });

        bulgakov::Shape* shapes[] = { &rectangle, &ring, &ellipse };
        const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "BEFORE\n";
        bulgakov::printShapes(shapes, count);

        bulgakov::point_t pivot{};
        double k = 0.0;
        if (!(std::cin >> pivot.x >> pivot.y >> k))
        {
            std::cerr << "ERROR: expected three numbers: x y k\n";
            return 1;
        }

        char tail = '\0';
        while (std::cin.get(tail) && tail != '\n')
        {
            if (!std::isspace(static_cast<unsigned char>(tail)))
            {
                throw std::invalid_argument("Unexpected characters after scale");
            }
        }

        bulgakov::scaleAll(shapes, count, pivot, k);
        std::cout << "AFTER\n";
        bulgakov::printShapes(shapes, count);
    }
    catch (const std::exception& error)
    {
        std::cerr << "ERROR: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
