#include <iostream>
#include <cstring>
#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <new>
#include <utility>
#include <limits>

class ASCIIString
{
public:
    ASCIIString()
        : data_(new char[1]), size_(0), capacity_(1)
    {
        data_[0] = '\0';
    }

    explicit ASCIIString(const char* str)
        : data_(nullptr), size_(std::strlen(str)),
          capacity_(size_ + 1)
    {
        data_ = new char[capacity_];
        std::memcpy(data_, str, size_ + 1);
    }

    ASCIIString(const ASCIIString& other)
        : data_(new char[other.size_ + 1]),
          size_(other.size_),
          capacity_(other.size_ + 1)
    {
        std::memcpy(data_, other.data_, size_ + 1);
    }

    ASCIIString(ASCIIString&& other) noexcept
        : data_(other.data_),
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

    ASCIIString& operator=(const ASCIIString& other)
    {
        if (this != &other)
        {
            ASCIIString temp(other);
            swap(temp);
        }

        return *this;
    }

    ASCIIString& operator=(ASCIIString&& other) noexcept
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

        for (std::size_t i = position;
             i + count <= size_; ++i)
        {
            data_[i] = data_[i + count];
        }

        size_ -= count;
    }

    char& operator[](std::size_t index)
    {
        return data_[index];
    }

    const char& operator[](std::size_t index) const
    {
        return data_[index];
    }

    char* data()
    {
        return data_;
    }

    const char* c_str() const
    {
        return data_;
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
    char* data_;
    std::size_t size_;
    std::size_t capacity_;

    void expand()
    {
        std::size_t newCapacity =
            capacity_ == 0 ? 1 : capacity_ * 2;

        char* newData = new char[newCapacity];

        if (data_ != nullptr)
        {
            std::memcpy(newData, data_, size_ + 1);
        }
        else
        {
            newData[0] = '\0';
        }

        delete[] data_;

        data_ = newData;
        capacity_ = newCapacity;
    }

    void swap(ASCIIString& other) noexcept
    {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
};

std::istream& getline(std::istream& input, ASCIIString& str)
{
    str = ASCIIString();

    int symbol;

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
    const char* source,
    char* destination,
    std::size_t bufferSize)
{
    if (source == nullptr || destination == nullptr ||
        bufferSize == 0)
    {
        return 0;
    }

    std::size_t resultSize = 0;

    for (std::size_t i = 0; source[i] != '\0'; ++i)
    {
        unsigned char symbol =
            static_cast<unsigned char>(source[i]);

        if (!std::isdigit(symbol))
        {
            if (resultSize + 1 >= bufferSize)
            {
                destination[0] = '\0';
                return 0;
            }

            destination[resultSize] = source[i];
            ++resultSize;
        }
    }

    destination[resultSize] = '\0';

    return resultSize;
}

int main()
{
    try
    {
        ASCIIString source;

        std::cout << "Enter a string:\n";

        if (!getline(std::cin, source))
        {
            std::cerr << "Input error\n";
            return 1;
        }

        char* result = new char[source.size() + 1];

        std::size_t resultSize = removeDigits(
            source.c_str(),
            result,
            source.size() + 1
        );

        std::cout.write(result, resultSize);
        std::cout << '\n';

        delete[] result;
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << "Memory allocation error\n";
        return 1;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}