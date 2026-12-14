#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>

namespace vitvickij
{
  class ASCIIString
  {
  public:
    ASCIIString():
      data_(new char[1]),
      size_(0),
      capacity_(1)
    {
      data_[0] = '\0';
    }

    explicit ASCIIString(const char *str):
      data_(nullptr),
      size_(str == nullptr ? 0 : std::strlen(str)),
      capacity_(size_ + 1)
    {
      if (str == nullptr)
      {
        throw std::invalid_argument("Null string");
      }

      data_ = new char[capacity_];
      std::memcpy(data_, str, size_ + 1);
    }

    ASCIIString(const ASCIIString &other):
      data_(new char[other.size_ + 1]),
      size_(other.size_),
      capacity_(other.size_ + 1)
    {
      if (other.data_ != nullptr)
      {
        std::memcpy(data_, other.data_, size_ + 1);
      }
      else
      {
        data_[0] = '\0';
      }
    }

    ASCIIString(ASCIIString &&other) noexcept:
      data_(other.data_),
      size_(other.size_),
      capacity_(other.capacity_)
    {
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }

    ~ASCIIString()
    {
      delete[] data_;
    }

    ASCIIString &operator=(const ASCIIString &other)
    {
      if (this != &other)
      {
        ASCIIString temp(other);
        swap(temp);
      }

      return *this;
    }

    ASCIIString &operator=(ASCIIString &&other) noexcept
    {
      if (this != &other)
      {
        delete[] data_;

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
      }

      return *this;
    }

    void pushBack(char symbol)
    {
      if (size_ + 1 >= capacity_)
      {
        expand();
      }

      data_[size_] = symbol;
      ++size_;
      data_[size_] = '\0';
    }

    void insert(std::size_t position, char symbol)
    {
      if (position > size_)
      {
        throw std::out_of_range("Invalid position");
      }

      if (size_ + 1 >= capacity_)
      {
        expand();
      }

      for (std::size_t i = size_; i > position; --i)
      {
        data_[i] = data_[i - 1];
      }

      data_[position] = symbol;
      ++size_;
      data_[size_] = '\0';
    }

    void erase(std::size_t position, std::size_t count = 1)
    {
      if (position > size_)
      {
        throw std::out_of_range("Invalid position");
      }

      if (count > size_ - position)
      {
        count = size_ - position;
      }

      for (std::size_t i = position; i + count <= size_; ++i)
      {
        data_[i] = data_[i + count];
      }

      size_ -= count;
    }

    char &operator[](std::size_t index)
    {
      return data_[index];
    }

    const char &operator[](std::size_t index) const
    {
      return data_[index];
    }

    const char *cStr() const
    {
      return data_ == nullptr ? "" : data_;
    }

    std::size_t size() const
    {
      return size_;
    }

    std::size_t capacity() const
    {
      return capacity_;
    }

  private:
    char *data_;
    std::size_t size_;
    std::size_t capacity_;

    void expand()
    {
      if (capacity_ > std::numeric_limits<std::size_t>::max() / 2)
      {
        throw std::bad_alloc();
      }

      const std::size_t new_capacity = capacity_ == 0 ? 2 : capacity_ * 2;
      char *const new_data = new char[new_capacity];

      if (data_ != nullptr)
      {
        std::memcpy(new_data, data_, size_ + 1);
      }
      else
      {
        new_data[0] = '\0';
      }

      delete[] data_;

      data_ = new_data;
      capacity_ = new_capacity;
    }

    void swap(ASCIIString &other) noexcept
    {
      std::swap(data_, other.data_);
      std::swap(size_, other.size_);
      std::swap(capacity_, other.capacity_);
    }
  };

  std::istream &getline(std::istream &input, ASCIIString &str)
  {
    str = ASCIIString();

    int symbol = 0;

    while ((symbol = input.get()) != EOF && symbol != '\n')
    {
      str.pushBack(static_cast<char>(symbol));
    }

    if (symbol == EOF && str.size() == 0)
    {
      input.setstate(std::ios::failbit);
    }

    return input;
  }

  std::size_t removeDigits(
    const char *source,
    char *destination,
    std::size_t buffer_size)
  {
    if (source == nullptr || destination == nullptr || buffer_size == 0)
    {
      return 0;
    }

    std::size_t result_size = 0;

    for (std::size_t i = 0; source[i] != '\0'; ++i)
    {
      const unsigned char symbol = static_cast<unsigned char>(source[i]);

      if (symbol < '0' || symbol > '9')
      {
        if (result_size + 1 >= buffer_size)
        {
          destination[0] = '\0';
          return 0;
        }

        destination[result_size] = source[i];
        ++result_size;
      }
    }

    destination[result_size] = '\0';

    return result_size;
  }
}

int main()
{
  try
  {
    vitvickij::ASCIIString source;

    std::cout << "Enter a string:\n";

    if (!vitvickij::getline(std::cin, source))
    {
      if (std::cin.eof() && source.size() == 0)
      {
        return 0;
      }

      std::cerr << "Input error\n";
      return 1;
    }

    std::unique_ptr<char[]> destination(
      new char[source.size() + 1]);

    const std::size_t result_size = vitvickij::removeDigits(
      source.cStr(),
      destination.get(),
      source.size() + 1);

    std::cout << "String without digits:\n";
    std::cout.write(destination.get(), static_cast<std::streamsize>(result_size));
    std::cout << '\n';
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
