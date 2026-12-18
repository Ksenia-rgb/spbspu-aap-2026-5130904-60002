#ifndef STRING_FUNCTIONS_HPP
#define STRING_FUNCTIONS_HPP
#include <cstddef>
#include <iosfwd>

#include "word-sequence.hpp"

namespace udovichenko
{
  bool readInputLine(std::istream &input, char *&buf, std::size_t &size);
  bool readInputLine(std::istream &input, ASCIIString &string, char delimiter = '\n');
  bool readInputLine(std::istream &input, WordSequence &string, bool (*is_delimiter)(char));
  bool isSpaceChar(char ch);
}
#endif
