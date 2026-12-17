#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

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
  const int MAX_LENGTH = 1024;
  char text[MAX_LENGTH] = {};
  int length = 0;
  int symbol = std::getchar();

  if (symbol == EOF)
  {
    std::cerr << "error: the input string is empty\n";
    return EXIT_FAILURE;
  }

  while (symbol != '\n' && symbol != EOF)
  {
    if (length == MAX_LENGTH - 1)
    {
      std::cerr << "error: the input string does not fit into the buffer\n";
      return EXIT_FAILURE;
    }

    text[length] = static_cast< char >(symbol);
    ++length;
    symbol = std::getchar();
  }

  std::cout << ernazarov::hasCommonCharacters(text, "abs") << '\n';
  return EXIT_SUCCESS;
}
