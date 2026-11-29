#include <iostream>
#include <string>

int charpovtor(const char *stroka, int razmerstroki, char *sostavpovtora) noexcept;
void ubratpovtor(char *sostavpovtora) noexcept;

int main()
{
  std::string input;

  std::getline(std::cin, input);

  if (input.empty()) {
    std::cerr << "empty string" << "\n";
    return 1;
  }

  int razmer_stroki = input.size();

  char *stroka = nullptr;
  char *sostav = nullptr;
  try {
    stroka = new char[razmerstroki + 1];
    sostav = new char[razmerstroki + 1];
  }
  catch(...){
    std::cerr << "out of memory" << "\n";
    return 1;
  }
  for (int i = 0; i < razmerstroki; ++i) {
    stroka[i] = input[i];
  }

  stroka[razmerstroki] = '\0';

  charpovtor(stroka, razmerstroki, sostav);
  ubratpovtor(sostav);

  std::cout << sostav << '\n';

  delete[] stroka;
  delete[] sostav;

  return 0;
}

int charpovtor(const char *stroka, int razmerstroki, char *sostavpovtora) noexcept
{
  int count = 0;

  for (int i = 0; i < razmer_stroki; ++i) {
    for (int j = i + 1; j < razmer_stroki; ++j) {
      if (stroka[i] == stroka[j]) {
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
  int element[10000] = {0};
  int write = 0;

  for (int read = 0; sostavpovtora[read] != '\0'; ++read) {
    unsigned char c = sostavpovtora[read];

    if (element[c] == 0) {
      sostavpovtora[write] = c;
      write++;
      element[c] = 1;
    }
  }

  sostavpovtora[write] = '\0';
}
