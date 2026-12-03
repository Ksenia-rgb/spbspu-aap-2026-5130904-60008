#include <iostream>
#include <cmath>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "circle.hpp"
#include "bubble.hpp"

namespace stremetskiy
{
    
}

int main()
{
    stremetskiy::point_t a;
    a.x = 10;
    a.y = 10;
    stremetskiy::Rectangle rec(12, 5, a);
    std::cout << rec.getArea() << "\n";
    return 0;
}

namespace stremetskiy
{

}