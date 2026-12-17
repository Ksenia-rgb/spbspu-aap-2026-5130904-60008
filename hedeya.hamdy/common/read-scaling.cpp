#ifndef READ_SCALING_CPP
#define READ_SCALING_CPP

#include "read-scaling.hpp"

#include <cctype>
#include <cmath>
#include <iostream>

namespace hedeya
{
  namespace
  {
    bool readNumber(double& value)
    {
      if (!(std::cin >> value))
      {
        return false;
      }
      const int next = std::cin.peek();
      return next == std::istream::traits_type::eof() || std::isspace(static_cast< unsigned char >(next)) != 0;
    }
  }

  bool readScalingParameters(double& x, double& y, double& factor)
  {
    if (!readNumber(x) || !readNumber(y) || !readNumber(factor))
    {
      return false;
    }
    return std::isfinite(x) && std::isfinite(y) && std::isfinite(factor);
  }
}

#endif
