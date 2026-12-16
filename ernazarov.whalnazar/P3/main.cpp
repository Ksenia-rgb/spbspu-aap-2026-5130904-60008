#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <new>

namespace ernazarov
{
  const int MAX_ELEMENTS = 10000;
  const int PROCESSING_FAILURE = 2;

  int readElements(std::istream& input, int* elements, long long element_count)
  {
    for (long long index = 0; index < element_count; ++index)
    {
      if (!(input >> elements[index]))
      {
        return 0;
      }
    }

    return 1;
  }

  long long maxDiagonalSum(const int* elements, int row_count, int column_count)
  {
    if (row_count == 0 || column_count == 0)
    {
      return 0;
    }

    const int secondary_diagonal = column_count - 1;
    long long max_sum = 0;
    bool found = false;

    for (int diagonal = 0; diagonal < row_count + column_count - 1; ++diagonal)
    {
      if (diagonal == secondary_diagonal)
      {
        continue;
      }

      long long diagonal_sum = 0;

      for (int row = 0; row < row_count; ++row)
      {
        const int column = diagonal - row;

        if (column >= 0 && column < column_count)
        {
          diagonal_sum += elements[row * column_count + column];
        }
      }

      if (!found || diagonal_sum > max_sum)
      {
        max_sum = diagonal_sum;
        found = true;
      }
    }

    return max_sum;
  }
}

int main(int argument_count, char* argument_values[])
{
  if (argument_count != 4)
  {
    std::cerr << "usage: ./lab num input output\n";
    return EXIT_FAILURE;
  }

  const bool fixed_storage = std::strcmp(argument_values[1], "1") == 0;

  if (!fixed_storage && std::strcmp(argument_values[1], "2") != 0)
  {
    std::cerr << "error: the first argument must be 1 or 2\n";
    return EXIT_FAILURE;
  }

  const char* const MATRIX_ERROR = "error: the input file does not contain a matrix";
  std::ifstream input_file(argument_values[2]);
  int row_count = 0;
  int column_count = 0;

  if (!input_file.is_open() || !(input_file >> row_count >> column_count) || row_count < 0 || column_count < 0)
  {
    std::cerr << MATRIX_ERROR << '\n';
    return ernazarov::PROCESSING_FAILURE;
  }

  const long long element_count = static_cast< long long >(row_count) * column_count;
  int fixed_elements[ernazarov::MAX_ELEMENTS] = {};
  int* elements = fixed_elements;

  if (!fixed_storage)
  {
    elements = new (std::nothrow) int[element_count];

    if (elements == nullptr)
    {
      std::cerr << "error: there is not enough memory for the matrix\n";
      return ernazarov::PROCESSING_FAILURE;
    }
  }
  else if (element_count > ernazarov::MAX_ELEMENTS)
  {
    std::cerr << "error: the matrix does not fit into the fixed size array\n";
    return ernazarov::PROCESSING_FAILURE;
  }

  if (ernazarov::readElements(input_file, elements, element_count) == 0)
  {
    if (!fixed_storage)
    {
      delete[] elements;
    }

    std::cerr << MATRIX_ERROR << '\n';
    return ernazarov::PROCESSING_FAILURE;
  }

  const long long result = ernazarov::maxDiagonalSum(elements, row_count, column_count);

  if (!fixed_storage)
  {
    delete[] elements;
  }

  std::ofstream output_file(argument_values[3]);

  if (!output_file.is_open())
  {
    std::cerr << "error: the output file cannot be written\n";
    return ernazarov::PROCESSING_FAILURE;
  }

  output_file << result << '\n';
  return EXIT_SUCCESS;
}
