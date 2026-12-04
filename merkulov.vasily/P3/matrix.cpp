#include "matrix.hpp"
#include <cctype>
#include <istream>
#include <limits>
#include <stdexcept>

namespace merkulov {
  static void readSeparator(std::istream & input)
  {
    if (input.eof()) {
      return;
    }
    char separator = 0;
    if (!input.get(separator)) {
      if (input.bad() || !input.eof()) {
        throw std::runtime_error("Failed to read the matrix");
      }
    } else if (!std::isspace(static_cast< unsigned char >(separator))) {
      throw std::runtime_error("Expected whitespace between numbers");
    }
  }
}

std::size_t merkulov::readDimension(std::istream & input)
{
  long long value = 0;
  input >> value;
  if (input.fail() || (value < 0)) {
    throw std::runtime_error("Invalid matrix dimensions");
  }
  if (static_cast< unsigned long long >(value) > std::numeric_limits< std::size_t >::max()) {
    throw std::runtime_error("Matrix dimension is too large");
  }
  readSeparator(input);
  return static_cast< std::size_t >(value);
}

void merkulov::readMatrix(std::istream & input, int * matrix, std::size_t size)
{
  for (std::size_t index = 0; index < size; ++index) {
    input >> matrix[index];
    if (input.fail()) {
      throw std::runtime_error("Invalid matrix element");
    }
    readSeparator(input);
  }
  char extra = 0;
  if (input >> extra) {
    throw std::runtime_error("Unexpected data after the matrix");
  }
  if (input.bad() || !input.eof()) {
    throw std::runtime_error("Failed to read the matrix");
  }
}

std::size_t merkulov::findLongestColumn(const int * matrix, std::size_t rows, std::size_t columns)
{
  if ((rows == 0) || (columns == 0)) {
    return 0;
  }
  std::size_t longest = 1;
  std::size_t result = 1;
  for (std::size_t column = 0; column < columns; ++column) {
    std::size_t length = 1;
    for (std::size_t row = 1; row < rows; ++row) {
      if (matrix[row * columns + column] == matrix[(row - 1) * columns + column]) {
        ++length;
      } else {
        length = 1;
      }
      if (length > longest) {
        longest = length;
        result = column + 1;
      }
    }
  }
  return result;
}

std::size_t merkulov::processMatrix(std::istream & input, bool use_fixed_array)
{
  const std::size_t rows = readDimension(input);
  const std::size_t columns = readDimension(input);
  if ((columns != 0) && (rows > std::numeric_limits< std::size_t >::max() / columns)) {
    throw std::runtime_error("Matrix is too large");
  }
  const std::size_t size = rows * columns;
  if (use_fixed_array) {
    const std::size_t capacity = 10000;
    if (size > capacity) {
      throw std::runtime_error("Matrix exceeds the fixed array capacity");
    }
    int matrix[capacity] = {};
    readMatrix(input, matrix, size);
    return findLongestColumn(matrix, rows, columns);
  }
  int * const matrix = new int[size];
  std::size_t result = 0;
  try {
    readMatrix(input, matrix, size);
    result = findLongestColumn(matrix, rows, columns);
  } catch (...) {
    delete[] matrix;
    throw;
  }
  delete[] matrix;
  return result;
}
