#include "string.hpp"
#include <cstddef>
#include <istream>
#include <limits>
#include <stdexcept>

char * merkulov::readLine(std::istream & input)
{
  constexpr std::size_t initial_capacity = 128;
  std::size_t capacity = initial_capacity;
  std::size_t length = 0;
  char * line = new char[capacity];
  try {
    char symbol = '\0';
    while (input.get(symbol) && (symbol != '\n')) {
      if (symbol == '\0') {
        throw std::runtime_error("A null character cannot be part of a C string");
      }
      if (length == capacity - 1) {
        if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
          throw std::length_error("The line is too long");
        }
        capacity *= 2;
        char * const larger = new char[capacity];
        for (std::size_t i = 0; i < length; ++i) {
          larger[i] = line[i];
        }
        delete[] line;
        line = larger;
      }
      line[length] = symbol;
      ++length;
    }
    if (!input) {
      throw std::runtime_error("Expected a line ending with a newline");
    }
  } catch (...) {
    delete[] line;
    throw;
  }
  line[length] = '\0';
  return line;
}

char * merkulov::interleave(char * destination, const char * first, const char * second)
{
  std::size_t i = 0;
  std::size_t j = 0;
  std::size_t pos = 0;
  while ((first[i] != '\0') || (second[j] != '\0')) {
    if (first[i] != '\0') {
      destination[pos++] = first[i++];
    }
    if (second[j] != '\0') {
      destination[pos++] = second[j++];
    }
  }
  destination[pos] = '\0';
  return destination;
}
