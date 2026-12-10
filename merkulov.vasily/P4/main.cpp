#include <cstddef>
#include <cstring>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include "string.hpp"

namespace {
  bool hasAdjacentEqual(const char * text)
  {
    while (*text != '\0') {
      if (*text == *(text + 1)) {
        return true;
      }
      ++text;
    }
    return false;
  }
}

int main()
{
  char * input = nullptr;
  char * result = nullptr;
  int status = 0;
  try {
    input = merkulov::readLine(std::cin);
    const char second[] = "def ";
    const std::size_t first_length = std::strlen(input);
    if (first_length > std::numeric_limits< std::size_t >::max() - sizeof(second)) {
      throw std::length_error("The result is too long");
    }
    result = new char[first_length + sizeof(second)];
    merkulov::interleave(result, input, second);
    std::cout << hasAdjacentEqual(input) << '\n' << result << '\n';
    std::cout.flush();
    if (!std::cout) {
      throw std::runtime_error("Failed to write the results");
    }
  } catch (const std::exception & error) {
    std::cerr << error.what() << '\n';
    status = 1;
  }
  delete[] result;
  delete[] input;
  return status;
}
