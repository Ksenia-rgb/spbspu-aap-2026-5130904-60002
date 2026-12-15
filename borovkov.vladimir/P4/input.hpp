#ifndef INPUT_HPP
#define INPUT_HPP

#include "string.hpp"

#include <istream>

namespace borovkov
{
  String* getLine(std::istream& in, int count, bool (*is_delimiter)(char));

  bool isspace(char element);
}

#endif
