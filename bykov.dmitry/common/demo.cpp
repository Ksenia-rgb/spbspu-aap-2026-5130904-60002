#include <geometry.hpp>
#include <cstddef>
#include <base-types.hpp>
#include <cctype>
#include <iostream>

namespace bykov
{
  static bool readNumber(std::istream& input, double& value)
  {
    if (!(input >> value))
    {
      return false;
    }
    const int next = input.peek();
    return input.eof() || std::isspace(next);
  }
}

int bykov::runDemo(Shape* const* shapes, std::size_t count)
{
  std::cout << "Before\n";
  bykov::printShapes(std::cout, shapes, count);

  bykov::point_t center = {};
  double factor = 0.0;
  if (!bykov::readNumber(std::cin, center.x) || !bykov::readNumber(std::cin, center.y)
      || !bykov::readNumber(std::cin, factor))
  {
    std::cerr << "Error: expected center x, center y and scale factor\n";
    return 1;
  }
  bykov::scaleShapes(shapes, count, center, factor);
  std::cout << "After\n";
  bykov::printShapes(std::cout, shapes, count);
  if (!std::cout)
  {
    std::cerr << "Error: cannot write shape parameters\n";
    return 1;
  }
  return 0;
}
