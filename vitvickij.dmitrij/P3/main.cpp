#include <climits>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>

namespace vitvickij
{
  const std::string INC_NUM_OF_ARG = "Incorrect number of arguments";
  const std::string INC_NUM = "Incorrect task number";
  const std::string INV_VAL = "Invalid matrix data";

  constexpr int INVALID_ARGS_EXIT_CODE = 1;
  constexpr int INVALID_DATA_EXIT_CODE = 2;
  constexpr int MAX_SIZE_ARR = 10000;

  int getFixArray(std::ifstream& input, int row, int col);
  int getDynamicArray(std::ifstream& input, int row, int col);
  int countEl(const int* arr, int row, int col);
  void checkExtraData(std::ifstream& input);
}

int main(int argc, char** argv)
{
  if (argc != 4)
  {
    std::cerr << vitvickij::INC_NUM_OF_ARG << "\n";
    return vitvickij::INVALID_ARGS_EXIT_CODE;
  }

  if ((argv[1][0] != '1' && argv[1][0] != '2') || argv[1][1] != '\0')
  {
    std::cerr << vitvickij::INC_NUM << "\n";
    return vitvickij::INVALID_ARGS_EXIT_CODE;
  }

  std::ifstream input(argv[2]);
  std::ofstream output(argv[3]);

  if (!input || !output)
  {
    std::cerr << vitvickij::INV_VAL << "\n";
    return vitvickij::INVALID_DATA_EXIT_CODE;
  }

  int row = 0;
  int col = 0;
  int res = 0;

  try
  {
    if (!(input >> row >> col) || row < 0 || col < 0)
    {
      throw std::invalid_argument(vitvickij::INV_VAL);
    }

    if (argv[1][0] == '1')
    {
      res = vitvickij::getFixArray(input, row, col);
    }
    else
    {
      res = vitvickij::getDynamicArray(input, row, col);
    }

    vitvickij::checkExtraData(input);

    output << res << "\n";
    output.flush();

    if (!output)
    {
      std::cerr << "Write error\n";
      return vitvickij::INVALID_DATA_EXIT_CODE;
    }

    output.close();

    if (!output)
    {
      std::cerr << "Write error\n";
      return vitvickij::INVALID_DATA_EXIT_CODE;
    }
  }
  catch (const std::invalid_argument& ex)
  {
    std::cerr << "Invalid_argument: " << ex.what() << "\n";
    return vitvickij::INVALID_DATA_EXIT_CODE;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Memory allocation failed\n";
    return vitvickij::INVALID_DATA_EXIT_CODE;
  }

  return EXIT_SUCCESS;
}

namespace vitvickij
{
  void checkExtraData(std::ifstream& input)
  {
    input >> std::ws;

    if (input.peek() != std::char_traits< char >::eof())
    {
      throw std::invalid_argument(INV_VAL);
    }

    if (input.bad())
    {
      throw std::invalid_argument(INV_VAL);
    }
  }

  int getFixArray(std::ifstream& input, int row, int col)
  {
    if (row != 0 && col > MAX_SIZE_ARR / row)
    {
      throw std::invalid_argument(INV_VAL);
    }

    int arr[MAX_SIZE_ARR] = {};

    for (int i = 0; i < row; ++i)
    {
      for (int j = 0; j < col; ++j)
      {
        if (!(input >> arr[i * col + j]))
        {
          throw std::invalid_argument(INV_VAL);
        }
      }
    }

    return countEl(arr, row, col);
  }

  int getDynamicArray(std::ifstream& input, int row, int col)
  {
    if (col != 0 && row > INT_MAX / col)
    {
      throw std::invalid_argument(INV_VAL);
    }

    if (row == 0 || col == 0)
    {
      return 0;
    }

    const int size = row * col;
    const std::unique_ptr< int[] > arr(new int[size]{});

    for (int i = 0; i < row; ++i)
    {
      for (int j = 0; j < col; ++j)
      {
        if (!(input >> arr[i * col + j]))
        {
          throw std::invalid_argument(INV_VAL);
        }
      }
    }

    return countEl(arr.get(), row, col);
  }

  int countEl(const int* arr, int row, int col)
  {
    int res = 0;

    if (row < 3 || col < 3)
    {
      return 0;
    }

    for (int i = 1; i < row - 1; ++i)
    {
      for (int j = 1; j < col - 1; ++j)
      {
        const int current = arr[i * col + j];
        bool is_min = true;

        for (int di = -1; di <= 1; ++di)
        {
          for (int dj = -1; dj <= 1; ++dj)
          {
            if (di == 0 && dj == 0)
            {
              continue;
            }

            if (current >= arr[(i + di) * col + (j + dj)])
            {
              is_min = false;
              break;
            }
          }

          if (!is_min)
          {
            break;
          }
        }

        if (is_min)
        {
          ++res;
        }
      }
    }

    return res;
  }
}
