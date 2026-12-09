#ifndef STRING_UTILS_HPP
#define STRING_UTILS_HPP

#include "string.hpp"

namespace borovkov
{
  int findSimilarElementsInTwoLines(const String& str1, const String& str2);

  void createNewLinesWithElementsOnTheirPosition(const String& str1, const String& str2, String& str3);
}

#endif
