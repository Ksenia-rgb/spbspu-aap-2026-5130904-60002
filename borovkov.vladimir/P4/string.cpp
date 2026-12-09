#include "string.hpp"

#include <cstring>
#include <stdexcept>

namespace borovkov
{
  String::String():
    data_(nullptr),
    factor_(2),
    memory_(2)
  {
    data_ = new char[memory_];
    data_[0] = '\0';
  }

  String::String(size_t count, char ch):
    data_(nullptr),
    factor_(2),
    memory_((count + 1) * factor_)
  {
    data_ = new char[memory_];
    std::memset(data_, ch, count);
    data_[count] = '\0';
  }

  String::String(const String& other):
    data_(new char[other.memory_]),
    factor_(other.factor_),
    memory_(other.memory_)
  {
    const size_t len = std::strlen(other.data_);
    std::memcpy(data_, other.data_, len + 1);
  }

  String& String::operator=(const String& other)
  {
    if (this == &other)
    {
      return *this;
    }
    char* const new_data = new char[other.memory_];
    const size_t len = std::strlen(other.data_);
    std::memcpy(new_data, other.data_, len + 1);

    delete[] data_;
    data_ = new_data;

    factor_ = other.factor_;
    memory_ = other.memory_;
    return *this;
  }

  String::String(String&& other) noexcept:
    data_(nullptr),
    factor_(other.factor_),
    memory_(other.memory_)
  {
    data_ = other.data_;
    other.data_ = nullptr;
    other.factor_ = 0;
    other.memory_ = 0;
  }

  String& String::operator=(String&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    delete[] data_;
    data_ = other.data_;
    factor_ = other.factor_;
    memory_ = other.memory_;

    other.data_ = nullptr;
    other.factor_ = 0;
    other.memory_ = 0;

    return *this;
  }

  String::~String()
  {
    factor_ = 0;
    memory_ = 0;
    delete[] data_;
  }

  void String::append(char element, size_t pos)
  {
    const size_t len = std::strlen(data_);
    if (pos > len)
    {
      throw std::invalid_argument("Incorrect position");
    }
    if (len + 2 > memory_)
    {
      memory_ *= factor_;
      char* const new_data = new char[memory_];
      std::memcpy(new_data, data_, pos);
      new_data[pos] = element;
      std::memcpy(new_data + pos + 1, data_ + pos, len - pos + 1);

      delete[] data_;
      data_ = new_data;
    }
    else
    {
      std::memmove(data_ + pos + 1, data_ + pos, len - pos + 1);
      data_[pos] = element;
    }
  }

  void String::remove(size_t pos)
  {
    const size_t len = std::strlen(data_);
    if (pos >= len)
    {
      throw std::invalid_argument("Incorrect position");
    }
    std::memmove(data_ + pos, data_ + pos + 1, len - pos);
  }

  char String::get(size_t pos) const
  {
    if (pos > std::strlen(data_))
    {
      throw std::invalid_argument("Incorrect input!!!");
    }
    return data_[pos];
  }

  char* String::getPtr() const
  {
    return data_;
  }
}
