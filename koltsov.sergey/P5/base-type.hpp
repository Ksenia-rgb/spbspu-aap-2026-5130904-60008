#ifndef BASE_TYPE_HPP
#define BASE_TYPE_HPP

namespace koltsov
{
    struct point_t
    {
        double x;
        double y;
    };

    struct rectangle_t
    {
        double width;
        double height;
        point_t pos;
    };

    struct xquare_t
    {
        double side;
        point_t pos;
    };
}

#endif
