#include <cstddef>
#include <exception>
#include <iostream>
#if __has_include(<demo.hpp>)
#include <demo.hpp>
#else
#include "../common/demo.hpp"
#endif

int main()
{
  constexpr std::size_t count = 3;
  merkulov::Shape **shapes = nullptr;
  int status = 0;
  try {
    shapes = new merkulov::Shape *[count]();
    shapes[0] = merkulov::makeRectangle().clone();
    shapes[1] = merkulov::makeSquare().clone();
    shapes[2] = merkulov::makeQuad().clone();
    status = merkulov::runDemo(shapes, count);
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    status = 1;
  }
  if (shapes != nullptr) {
    for (std::size_t i = 0; i < count; ++i) {
      delete shapes[i];
    }
    delete[] shapes;
  }
  return status;
}
