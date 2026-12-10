#ifndef STRING_HPP
#define STRING_HPP

#include <iosfwd>

namespace merkulov {
  char * readLine(std::istream & input);
  char * interleave(char * destination, const char * first, const char * second);
}

#endif
