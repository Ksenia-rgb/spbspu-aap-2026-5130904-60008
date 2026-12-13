#include <cstdlib>
#include <iostream>

namespace ernazarov
{
  bool isPythagoreanTriple(int first_value, int second_value, int third_value)
  {
    const long long first_square = static_cast< long long >(first_value) * first_value;
    const long long second_square = static_cast< long long >(second_value) * second_value;
    const long long third_square = static_cast< long long >(third_value) * third_value;

    return first_square + second_square == third_square;
  }
}

int main()
{
  int older_value = 0;
  int previous_value = 0;
  int value_count = 0;
  int triple_count = 0;

  while (true)
  {
    int value = 0;
    std::cin >> value;

    if (std::cin.fail())
    {
      if (std::cin.eof())
      {
        break;
      }

      std::cerr << "error: the input is not a sequence of integers\n";
      return EXIT_FAILURE;
    }

    if (value == 0)
    {
      break;
    }

    if (value_count >= 2 && ernazarov::isPythagoreanTriple(older_value, previous_value, value))
    {
      ++triple_count;
    }

    older_value = previous_value;
    previous_value = value;
    ++value_count;
  }

  std::cout << triple_count << '\n';
  return EXIT_SUCCESS;
}
