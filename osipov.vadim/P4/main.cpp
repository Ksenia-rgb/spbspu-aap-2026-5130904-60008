#include <iostream>
#include <new>

namespace osipov
{
  int charpovtor(const char *stroka, int razmerstroki, char *sostavpovtora) noexcept;
  void ubratpovtor(char *sostavpovtora) noexcept;
}

int main()
{
  char *stroka = nullptr;
  char *sostav = nullptr;
  int razmerstroki = 0;
  const int constanta = 16;
  int capacity = constanta;

  try
  {
    stroka = new char[capacity];
    char ch = 0;
    while (std::cin.get(ch) && ch != '\n')
    {
      if (razmerstroki + 1 >= capacity)
      {
        const int newcapacity = capacity * 2;
        char *const temp = new char[newcapacity];
        for (int i = 0; i < razmerstroki; ++i)
        {
          temp[i] = stroka[i];
        }
        delete[] stroka;
        stroka = temp;
        capacity = newcapacity;
      }
      stroka[razmerstroki] = ch;
      razmerstroki++;
    }

    if (std::cin.fail() && razmerstroki == 0)
    {
      delete[] stroka;
      delete[] sostav;
      std::cerr << "no input" << "\n";
      return 1;
    }

    stroka[razmerstroki] = '\0';
    sostav = new char[razmerstroki + 1];
  }
  catch (...)
  {
    std::cerr << "out of memory" << "\n";
    delete[] stroka;
    delete[] sostav;
    return 1;
  }

  osipov::charpovtor(stroka, razmerstroki, sostav);
  osipov::ubratpovtor(sostav);

  std::cout << sostav << '\n';

  delete[] stroka;
  delete[] sostav;

  return 0;
}

namespace osipov
{

  int charpovtor(const char *stroka, int razmerstroki, char *sostavpovtora) noexcept
  {
    int count = 0;

    for (int i = 0; i < razmerstroki; ++i)
    {
      for (int j = i + 1; j < razmerstroki; ++j)
      {
        if (stroka[i] == stroka[j])
        {
          sostavpovtora[count] = stroka[i];
          count++;
          break;
        }
      }
    }

    sostavpovtora[count] = '\0';

    return count;
  }

  void ubratpovtor(char *sostavpovtora) noexcept
  {
    const int simvolov = 256;
    int element[simvolov] = {0};
    int write = 0;

    for (int read = 0; sostavpovtora[read] != '\0'; ++read)
    {
      const unsigned char c = sostavpovtora[read];

      if (element[c] == 0)
      {
        sostavpovtora[write] = c;
        write++;
        element[c] = 1;
      }
    }

    sostavpovtora[write] = '\0';
  }

}
