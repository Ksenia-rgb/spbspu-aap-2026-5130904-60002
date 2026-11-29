#ifndef WORD_SEQUENCE_HPP
#define WORD_SEQUENCE_HPP
#include "ascii-string.hpp"

namespace udovichenko
{
  class WordSequence
  {
  public:
    WordSequence() = default;
    WordSequence(const WordSequence &other);
    WordSequence(WordSequence &&other) noexcept;
    WordSequence &operator=(const WordSequence &other);
    WordSequence &operator=(WordSequence &&other) noexcept;
    ~WordSequence();

    ASCIIString &operator[](std::size_t index);
    const ASCIIString &operator[](std::size_t index) const;

    void append(const ASCIIString &str);
    void append(ASCIIString &&str);

    ASCIIString &at(std::size_t index);
    const ASCIIString &at(std::size_t index) const;
    std::size_t size() const;

  private:
    std::size_t size_ = 0;
    ASCIIString *data_ = nullptr;

    void swap(WordSequence &other) noexcept;
  };
}

#endif
