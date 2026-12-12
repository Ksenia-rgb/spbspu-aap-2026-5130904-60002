#include <exception>
#include <iostream>
#include <new>
#include <cstddef>
#include <diamond.hpp>
#include <geometry.hpp>
#include <rectangle.hpp>
#include <ring.hpp>
#include <shape.hpp>

int main()
{
  const int error_code = 1;
  constexpr std::size_t count = 3;
  bykov::Shape* shapes[count] = {};
  int status = error_code;
  try
  {
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;
    constexpr double inner_radius = 1.0;
    constexpr double outer_radius = 3.0;
    constexpr double diagonal_x = 6.0;
    constexpr double diagonal_y = 4.0;
    constexpr double offset = 5.0;
    std::size_t used = 0;
    shapes[used++] = new bykov::Rectangle({0.0, 0.0}, rectangle_width, rectangle_height);
    shapes[used++] = new bykov::Ring({offset, 0.0}, inner_radius, outer_radius);
    shapes[used++] = new bykov::Diamond({0.0, offset}, diagonal_x, diagonal_y);
    status = bykov::runDemo(shapes, used);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Error: not enough memory for shapes\n";
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
  }
  for (const bykov::Shape* const shape : shapes)
  {
    delete shape;
  }
  return status;
}
