#include <cstdlib>
#include <cstring>
#include <iostream>
#include <new>

namespace ernazarov
{
  int hasCommonCharacters(const char* first_text, const char* second_text)
  {
    for (const char* first_symbol = first_text; first_symbol[0] != '\0'; ++first_symbol)
    {
      if (std::strchr(second_text, first_symbol[0]) != nullptr)
      {
        return 1;
      }
    }

    return 0;
  }
}

int main()
{
  const std::size_t INITIAL_CAPACITY = 16;
  std::size_t capacity = INITIAL_CAPACITY;
  std::size_t length = 0;
  char* text = new (std::nothrow) char[capacity];

  if (text == nullptr)
  {
    std::cerr << "error: failed to allocate memory\n";
    return EXIT_FAILURE;
  }

  std::cin >> std::noskipws;

  char symbol = '\0';
  if (!(std::cin >> symbol))
  {
    delete[] text;
    std::cerr << "error: the input string is empty\n";
    return EXIT_FAILURE;
  }

  while (symbol != '\n')
  {
    if (length + 2 > capacity)
    {
      const std::size_t new_capacity = capacity * 2;
      char* const new_text = new (std::nothrow) char[new_capacity];

      if (new_text == nullptr)
      {
        delete[] text;
        std::cerr << "error: failed to allocate memory\n";
        return EXIT_FAILURE;
      }

      std::memcpy(new_text, text, length);
      delete[] text;
      text = new_text;
      capacity = new_capacity;
    }

    text[length] = symbol;
    ++length;

    if (!(std::cin >> symbol))
    {
      break;
    }
  }

  text[length] = '\0';

  std::cout << ernazarov::hasCommonCharacters(text, "abs") << '\n';
  delete[] text;
  return EXIT_SUCCESS;
}
