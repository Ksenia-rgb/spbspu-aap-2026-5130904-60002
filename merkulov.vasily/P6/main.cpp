#include <exception>
#include <iostream>
#include <demo.hpp>
#include "composite-shape.hpp"

int main()
{
  try {
    merkulov::CompositeShape shapes;
    shapes.append(merkulov::makeSquare());
    shapes.preappend(merkulov::makeRectangle());
    shapes.append(merkulov::makeQuad());
    return merkulov::runDemo(shapes.data(), shapes.size());
  } catch (const std::exception & error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
