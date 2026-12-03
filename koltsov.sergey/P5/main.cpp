#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "xquare.hpp"

namespace koltsov
{
    constexpr double HALF = 0.5;

    constexpr double RECTANGLE_WIDTH = 4.0;
    constexpr double RECTANGLE_HEIGHT = 2.0;
    constexpr double RECTANGLE_X = 1.0;
    constexpr double RECTANGLE_Y = 2.0;

    constexpr double XQUARE_SIDE = 4.0;
    constexpr double XQUARE_X = 8.0;
    constexpr double XQUARE_Y = 2.0;

    constexpr std::size_t FIGURE_COUNT = 2;
    constexpr int DECIMAL_PRECISION = 2;

    constexpr const char* INVALID_INPUT = " invalid scaling parameters";
    constexpr const char* INVALID_SCALE = "Error: scale coefficient must be positive and finite";
    constexpr const char* EMPTY_FIGURES = "Cannot calculate frame for an empty collection";

    rectangle_t getTotalFrame(Shape* const figures[], std::size_t count);
    void printFrame(const rectangle_t& frame);
    void printFigures(Shape* const figures[], std::size_t count);
    void scaleFigures(Shape* const figures[], std::size_t count, point_t position, double coefficient);
}

int main()
{
    try {
        koltsov::Rectangle rectangle(
            koltsov::RECTANGLE_WIDTH,
            koltsov::RECTANGLE_HEIGHT,
            { koltsov::RECTANGLE_X, koltsov::RECTANGLE_Y }
        );

        koltsov::Xquare xquare(
            koltsov::XQUARE_SIDE,
            { koltsov::XQUARE_X, koltsov::XQUARE_Y }
        );

        koltsov::Shape* figures[koltsov::FIGURE_COUNT] = {
          &rectangle,
          &xquare,
        };

        std::cout << std::fixed << std::setprecision(koltsov::DECIMAL_PRECISION);

        std::cout << "Before scaling:\n";
        koltsov::printFigures(figures, koltsov::FIGURE_COUNT);

        double x = 0.0;
        double y = 0.0;
        double coefficient = 0.0;

        std::cout << "\nEnter scaling point coordinates and coefficient:\n";

        if (!(std::cin >> x >> y >> coefficient)
            || !std::isfinite(x)
            || !std::isfinite(y)
            || !std::isfinite(coefficient)
            || coefficient <= 0.0
            || !((std::cin >> std::ws).eof())) {
            throw std::invalid_argument(koltsov::INVALID_INPUT);
        }

        const koltsov::point_t position = { x, y };

        koltsov::scaleFigures(
            figures,
            koltsov::FIGURE_COUNT,
            position,
            coefficient
        );

        std::cout << "\nAfter scaling:\n";
        koltsov::printFigures(figures, koltsov::FIGURE_COUNT);
    }
    catch (const std::invalid_argument& exception) {
        std::cerr << exception.what() << "\n";
        return EXIT_FAILURE;
    }
    catch (const std::exception& exception) {
        std::cerr << exception.what() << "\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

koltsov::rectangle_t koltsov::getTotalFrame(
    Shape* const figures[],
    std::size_t count)
{
    if (count == 0) {
        throw std::invalid_argument(EMPTY_FIGURES);
    }

    const rectangle_t first_frame = figures[0]->getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width * HALF;
    double max_x = first_frame.pos.x + first_frame.width * HALF;
    double min_y = first_frame.pos.y - first_frame.height * HALF;
    double max_y = first_frame.pos.y + first_frame.height * HALF;

    for (std::size_t index = 1; index < count; ++index) {
        const rectangle_t frame = figures[index]->getFrameRect();

        const double left = frame.pos.x - frame.width * HALF;
        const double right = frame.pos.x + frame.width * HALF;
        const double bottom = frame.pos.y - frame.height * HALF;
        const double top = frame.pos.y + frame.height * HALF;

        if (left < min_x) {
            min_x = left;
        }

        if (right > max_x) {
            max_x = right;
        }

        if (bottom < min_y) {
            min_y = bottom;
        }

        if (top > max_y) {
            max_y = top;
        }
    }

    return rectangle_t{
      max_x - min_x,
      max_y - min_y,
      { (min_x + max_x) * HALF, (min_y + max_y) * HALF }
    };
}

void koltsov::printFrame(const rectangle_t& frame)
{
    std::cout << "Width: " << frame.width
        << ", Height: " << frame.height
        << ", Center: ("
        << frame.pos.x << ", "
        << frame.pos.y << ")\n";
}

void koltsov::printFigures(Shape* const figures[], std::size_t count)
{
    double total_area = 0.0;

    for (std::size_t index = 0; index < count; ++index) {
        const double area = figures[index]->getArea();
        const rectangle_t frame = figures[index]->getFrameRect();

        total_area += area;

        std::cout << "\nFigure " << index + 1 << ":\n";
        std::cout << "Area: " << area << "\n";
        std::cout << "Frame rectangle: ";

        printFrame(frame);
    }

    std::cout << "\nTotal area: " << total_area << "\n";

    std::cout << "Total frame rectangle: ";
    printFrame(getTotalFrame(figures, count));
}

void koltsov::scaleFigures(
    Shape* const figures[],
    std::size_t count,
    point_t position,
    double coefficient)
{
    if (!std::isfinite(coefficient) || coefficient <= 0.0) {
        throw std::invalid_argument(INVALID_SCALE);
    }

    for (std::size_t index = 0; index < count; ++index) {
        const point_t center = figures[index]->getFrameRect().pos;

        const point_t new_position = {
          position.x + coefficient * (center.x - position.x),
          position.y + coefficient * (center.y - position.y)
        };

        figures[index]->scale(coefficient, center);
        figures[index]->move(new_position);
    }
}
