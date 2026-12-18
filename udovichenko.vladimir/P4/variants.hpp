#ifndef VARIANTS_HPP
#define VARIANTS_HPP
#include "../common/ascii-string.hpp"

namespace udovichenko
{
  ASCIIString getCommonSymbolsString(const ASCIIString &str1, const ASCIIString &str2);
  int hasSameChars(const ASCIIString &str1, const ASCIIString &str2);
}
#endif
