#include "word-sequence.hpp"
#include <algorithm>
#include <stdexcept>

namespace udovichenko
{
  WordSequence::WordSequence(const WordSequence &other):
    size_(other.size_),
    data_(new ASCIIString[size_])
  {
    std::copy(other.data_, other.data_ + size_, data_);
  }

  WordSequence::WordSequence(WordSequence &&other) noexcept
  {
    swap(other);
  }

  WordSequence &WordSequence::operator=(const WordSequence &other)
  {
    if (this == &other)
    {
      return *this;
    }

    WordSequence temp{other};
    swap(temp);

    return *this;
  }

  WordSequence &WordSequence::operator=(WordSequence &&other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    delete[] data_;
    size_ = other.size_;
    data_ = other.data_;
    other.size_ = 0;
    other.data_ = nullptr;

    return *this;
  }

  WordSequence::~WordSequence()
  {
    delete[] data_;
  }

  ASCIIString &WordSequence::operator[](std::size_t index)
  {
    return data_[index];
  }

  const ASCIIString &WordSequence::operator[](std::size_t index) const
  {
    return data_[index];
  }

  void WordSequence::append(const ASCIIString &str)
  {
    const auto temp = new ASCIIString[size_ + 1];
    std::copy(data_, data_ + size_, temp);
    temp[size_] = str;
    delete[] data_;
    size_++;
    data_ = temp;
  }

  void WordSequence::append(ASCIIString &&str)
  {
    const auto temp = new ASCIIString[size_ + 1];
    if (size_ != 0)
    {
      std::copy(data_, data_ + size_, temp);
    }
    temp[size_] = std::move(str);

    delete[] data_;
    size_++;
    data_ = temp;
  }

  ASCIIString &WordSequence::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  const ASCIIString &WordSequence::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  std::size_t WordSequence::size() const
  {
    return size_;
  }

  void WordSequence::swap(WordSequence &other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(data_, other.data_);
  }
}
