#include "string.hpp"
#include <cstddef>
#include <cstring>
#include <istream>
#include <limits>
#include <stdexcept>

char * merkulov::readLine(std::istream & input)
{
  const std::size_t initial_capacity = 128;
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
        const std::size_t new_capacity = capacity * 2;
        char * const larger = new char[new_capacity];
        std::memcpy(larger, line, length);
        delete[] line;
        line = larger;
        capacity = new_capacity;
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
  char * output = destination;
  while ((*first != '\0') || (*second != '\0')) {
    if (*first != '\0') {
      *output = *first;
      ++output;
      ++first;
    }
    if (*second != '\0') {
      *output = *second;
      ++output;
      ++second;
    }
  }
  *output = '\0';
  return destination;
}
