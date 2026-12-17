#include <cstring>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include "matrix.hpp"

int main(int argc, char * argv[])
{
  const int argument_count = 4;
  if (argc != argument_count) {
    std::cerr << "Usage: lab 1|2 input output\n";
    return 1;
  }
  const bool use_fixed_array = std::strcmp(argv[1], "1") == 0;
  if (!use_fixed_array && (std::strcmp(argv[1], "2") != 0)) {
    std::cerr << "Storage mode must be 1 or 2\n";
    return 1;
  }
  try {
    std::ifstream input(argv[2]);
    if (!input) {
      throw std::runtime_error("Cannot open the input file");
    }
    const std::size_t result = merkulov::processMatrix(input, use_fixed_array);
    input.close();
    std::ofstream output(argv[3]);
    if (!output) {
      throw std::runtime_error("Cannot open the output file");
    }
    output << result << '\n';
    output.close();
    if (!output) {
      throw std::runtime_error("Failed to write the result");
    }
  } catch (const std::exception & error) {
    std::cerr << error.what() << '\n';
    return 2;
  }
  return 0;
}
