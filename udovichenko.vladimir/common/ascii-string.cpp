#include "ascii-string.hpp"
#include <cstring>
#include <stdexcept>
#include <algorithm>
#include <utility>

namespace udovichenko
{
  ASCIIString::ASCIIString(const ASCIIString &str)
  {
    if (str.size_ == 0)
    {
      return;
    }
    size_ = str.size_;
    capacity_ = str.capacity_;
    data_ = new char[capacity_ + 1];
    std::strcpy(data_, str.data_);
  }

  ASCIIString &ASCIIString::operator=(const ASCIIString &str)
  {
    if (this == &str)
    {
      return *this;
    }

    ASCIIString temp{str};
    swap(temp);

    return *this;
  }

  ASCIIString::ASCIIString(ASCIIString &&str) noexcept
  {
    swap(str);
  }

  ASCIIString &ASCIIString::operator=(ASCIIString &&str) noexcept
  {
    if (this == &str)
    {
      return *this;
    }
    delete[] data_;
    size_ = str.size_;
    capacity_ = str.capacity_;
    data_ = str.data_;

    str.size_ = 0;
    str.capacity_ = 0;
    str.data_ = nullptr;
    return *this;
  }

  ASCIIString::ASCIIString(const char *str)
  {
    if (!str)
    {
      throw std::invalid_argument("Invalid string");
    }
    size_ = std::strlen(str);
    capacity_ = size_;
    data_ = new char[capacity_ + 1];
    std::strcpy(data_, str);
  }

  ASCIIString::~ASCIIString()
  {
    delete[] data_;
  }

  bool ASCIIString::operator==(const char *str) const
  {
    return str != nullptr && std::strcmp(cStr(), str) == 0;
  }

  bool ASCIIString::operator==(const ASCIIString &str) const
  {
    return std::strcmp(cStr(), str.cStr()) == 0;
  }

  char &ASCIIString::operator[](std::size_t index)
  {
    return data_[index];
  }

  const char &ASCIIString::operator[](std::size_t index) const
  {
    return data_[index];
  }

  std::size_t ASCIIString::size() const
  {
    return size_;
  }

  std::size_t ASCIIString::capacity() const
  {
    return capacity_;
  }

  char *ASCIIString::data()
  {
    return data_;
  }

  const char *ASCIIString::data() const
  {
    return data_;
  }

  const char *ASCIIString::cStr() const
  {
    return data_ ? data_ : "";
  }

  char &ASCIIString::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  const char &ASCIIString::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  void ASCIIString::insert(std::size_t index, const char *str)
  {
    if (!str)
    {
      throw std::invalid_argument("Str is nullptr");
    }
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }
    const ASCIIString ascii_string{str};
    if (ascii_string.size_ == 0)
    {
      return;
    }
    reserve(calculateNewCapacity(size_ + ascii_string.size_));
    std::move_backward(data_ + index, data_ + size_ + 1, data_ + size_ + ascii_string.size_ + 1);
    std::copy(ascii_string.data_, ascii_string.data_ + ascii_string.size_, data_ + index);
    size_ += ascii_string.size_;
  }

  void ASCIIString::append(char c)
  {
    reserve(calculateNewCapacity(size_ + 1));
    data_[size_++] = c;
    data_[size_] = '\0';
  }

  void ASCIIString::erase()
  {
    if (!data_)
    {
      return;
    }
    size_ = 0;
    data_[0] = '\0';
  }

  void ASCIIString::erase(std::size_t index, std::size_t count)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }
    count = std::min(count, size_ - index);
    if (count == 0)
    {
      return;
    }
    std::move(data_ + index + count, data_ + size_ + 1, data_ + index);
    size_ -= count;
  }

  std::size_t ASCIIString::calculateNewCapacity(std::size_t required_size) const
  {
    constexpr std::size_t SMALL_CAPACITY = 4096;
    std::size_t new_capacity = capacity_;
    if (capacity_ == 0)
    {
      return required_size;
    }

    while (required_size > new_capacity)
    {
      std::size_t addition_capacity = new_capacity;
      if (new_capacity > SMALL_CAPACITY)
      {
        addition_capacity /= 2;
      }
      new_capacity += addition_capacity;
    }
    return new_capacity;
  }

  void ASCIIString::reserve(std::size_t new_capacity)
  {
    if (capacity_ >= new_capacity)
    {
      return;
    }
    const auto temp = new char[new_capacity + 1];
    if (data_)
    {
      std::copy(data_, data_ + size_ + 1, temp);
    }

    delete[] data_;
    data_ = temp;
    capacity_ = new_capacity;
  }

  void ASCIIString::swap(ASCIIString &other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(data_, other.data_);
  }
}
