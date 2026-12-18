#include "variants.hpp"
#include <cstring>

namespace udovichenko
{
  ASCIIString getCommonSymbolsString(const ASCIIString &str1, const ASCIIString &str2)
  {
    ASCIIString result;
    for (size_t i = 0; i < str1.size(); i++)
    {
      if (std::strchr(str2.cStr(), str1[i]))
      {
        result.append(str1[i]);
      }
    }

    return result;
  }

  int hasSameChars(const ASCIIString &str1, const ASCIIString &str2)
  {
    for (size_t i = 0; i < str1.size(); i++)
    {
      if (std::strchr(str2.cStr(), str1[i]))
      {
        return 1;
      }
    }

    return 0;
  }
}
