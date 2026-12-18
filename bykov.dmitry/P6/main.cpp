#include <exception>
#include "composite.hpp"
#include <shape.hpp>
#include <utility>
#include <iostream>
#include <new>
#include <diamond.hpp>
#include <geometry.hpp>
#include "group.hpp"
#include <rectangle.hpp>
#include <ring.hpp>

namespace bykov
{
  static void appendNew(Composite& shapes, Shape* shape)
  {
    try
    {
      shapes.append(shape);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }
}

int main()
{
  try
  {
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;
    constexpr double offset = 5.0;
    constexpr double inner_radius = 1.0;
    constexpr double outer_radius = 3.0;
    constexpr double diagonal_x = 6.0;
    constexpr double diagonal_y = 4.0;
    bykov::Group inner;
    bykov::appendNew(inner, new bykov::Rectangle({0.0, 0.0}, rectangle_width, rectangle_height));
    bykov::appendNew(inner, new bykov::Ring({offset, 0.0}, inner_radius, outer_radius));
    bykov::Group outer;
    bykov::appendNew(outer, new bykov::Diamond({0.0, offset}, diagonal_x, diagonal_y));
    bykov::appendNew(outer, new bykov::Group(std::move(inner)));
    bykov::Composite shapes;
    bykov::appendNew(shapes, new bykov::Rectangle({0.0, 0.0}, rectangle_width, rectangle_height));
    bykov::appendNew(shapes, new bykov::Group(std::move(outer)));
    return bykov::runDemo(shapes.data(), shapes.size());
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Error: not enough memory for shapes\n";
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
  }
  return 1;
}
