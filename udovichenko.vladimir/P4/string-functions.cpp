#include "string-functions.hpp"
#include <cstddef>
#include <istream>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include "ascii-string.hpp"
#include "word-sequence.hpp"

namespace udovichenko
{
  bool readInputLine(std::istream &input, char *&buf, std::size_t &size)
  {
    static constexpr std::size_t INITIAL_CAPACITY = 64;
    delete[] buf;
    buf = nullptr;
    std::size_t capacity = INITIAL_CAPACITY;
    size = 0;
    buf = new char[capacity + 1];
    try
    {
      char ch = '\0';
      while (input.get(ch) && ch != '\n')
      {
        if (size + 1 > capacity)
        {
          capacity *= 2;
          const auto temp = new char[capacity + 1];
          std::copy(buf, buf + size, temp);
          delete[] buf;
          buf = temp;
        }
        buf[size] = ch;
        size++;
      }
      buf[size] = '\0';
    }
    catch (...)
    {
      delete[] buf;
      buf = nullptr;
      throw;
    }

    if (size == 0 && input.eof())
    {
      delete[] buf;
      buf = nullptr;
      return false;
    }
    return true;
  }

  bool readInputLine(std::istream &input, ASCIIString &string)
  {
    string.erase();
    char ch = '\0';
    while (input.get(ch) && ch != '\n')
    {
      string.append(ch);
    }

    if (string.size() == 0 && input.eof())
    {
      return false;
    }

    return true;
  }

  bool readInputLine(std::istream &input, WordSequence &string, bool (*is_delimiter)(char))
  {
    char ch = '\0';
    ASCIIString current_word;
    while (input.get(ch) && ch != '\n')
    {
      if (is_delimiter(ch))
      {
        if (current_word.size() != 0)
        {
          string.append(std::move(current_word));
        }
        continue;
      }
      current_word.append(ch);
    }

    if (current_word.size() != 0)
    {
      string.append(std::move(current_word));
    }
    if (string.size() == 0 && input.eof())
    {
      return false;
    }

    return true;
  }

  bool isSpaceChar(char ch)
  {
    return std::isspace(static_cast< unsigned char >(ch)) != 0;
  }
}
