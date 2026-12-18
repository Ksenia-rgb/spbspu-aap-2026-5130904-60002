#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <cmath>
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "../common/string-functions.hpp"
#include "../common/word-sequence.hpp"
#include "../common/polymorph-shape.hpp"

namespace udovichenko
{
  double normalizeZero(double value)
  {
    constexpr double EPSILON = 0.05;
    return std::abs(value) < EPSILON ? 0.0 : value;
  }

  bool readShape(PolymorphShape &shape, const ASCIIString &word)
  {
    point_t p1;
    point_t p2;
    point_t p3;
    if (word == "RECTANGLE")
    {
      if (!(std::cin >> p1.x >> p1.y >> p2.x >> p2.y))
      {
        return false;
      }
      shape.append(new Rectangle{p1, p2});
    }
    else if (word == "TRIANGLE")
    {
      if (!(std::cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y))
      {
        return false;
      }
      shape.append(new Triangle{p1, p2, p3});
    }
    else if (word == "DIAMOND")
    {
      if (!(std::cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y))
      {
        return false;
      }
      shape.append(new Diamond{p1, p2, p3});
    }
    return true;
  }

  void printPolymorphicShape(const PolymorphShape &shape)
  {
    std::cout << shape.getArea();
    for (std::size_t i = 0; i < shape.size(); i++)
    {
      const rectangle_t &frame = shape.get(i).getFrameRect();
      std::cout << ' ' << normalizeZero(frame.center.x - frame.width / 2);
      std::cout << ' ' << normalizeZero(frame.center.y - frame.height / 2);
      std::cout << ' ' << normalizeZero(frame.center.x + frame.width / 2);
      std::cout << ' ' << normalizeZero(frame.center.y + frame.height / 2);
    }
    std::cout << '\n';
  }
}

int main()
{
  udovichenko::PolymorphShape shape;
  udovichenko::point_t scale_center;
  double scale_factor = 0;
  bool bad_shape_description = false;

  udovichenko::ASCIIString word;
  while (udovichenko::readInputLine(std::cin, word, ' '))
  {
    if (word.size() == 0)
    {
      continue;
    }
    if (word == "SCALE")
    {
      std::cin >> scale_center.x >> scale_center.y >> scale_factor;
      break;
    }
    try
    {
      if (!udovichenko::readShape(shape, word))
      {
        bad_shape_description = true;
      }
    }
    catch (const std::bad_alloc &e)
    {
      std::cerr << "Failed to allocate new shape: " << e.what() << '\n';
      return 1;
    }
    catch (...)
    {
      bad_shape_description = true;
    }
    std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
  }
  if (scale_factor <= 0)
  {
    std::cerr << "No input or input is invalid for scale\n";
    return 2;
  }
  if (shape.empty())
  {
    std::cerr << "Nothing to scale\n";
    return 2;
  }

  std::cout << std::fixed << std::setprecision(1);
  udovichenko::printPolymorphicShape(shape);
  const udovichenko::point_t old_center = shape.getFrameRect().center;
  shape.scale(scale_factor);
  const double x = scale_center.x + (old_center.x - scale_center.x) * scale_factor;
  const double y = scale_center.y + (old_center.y - scale_center.y) * scale_factor;
  shape.move({x, y});
  udovichenko::printPolymorphicShape(shape);

  if (bad_shape_description)
  {
    std::cerr << "Some shapes have invalid descriptions\n";
  }
  return 0;
}
