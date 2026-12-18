#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include "complexquad.hpp"
#include "rectangle.hpp"
#include "square.hpp"

namespace merkulov {
  bool readNumber(double & value)
  {
    if (!(std::cin >> value) || !std::isfinite(value)) {
      return false;
    }
    return std::cin.eof() || std::isspace(std::cin.peek());
  }

  bool readScale(point_t & pivot, double & factor)
  {
    if (!readNumber(pivot.x) || !readNumber(pivot.y) || !readNumber(factor) || (factor <= 0.0)) {
      return false;
    }
    char ch = 0;
    while (std::cin.get(ch) && (ch != '\n')) {
      if (!std::isspace(static_cast< unsigned char >(ch))) {
        return false;
      }
    }
    return !std::cin.bad();
  }

  void printShapes(const Shape * const shapes[], std::size_t count)
  {
    point_t lower = shapes[0]->getFrameRect().pos;
    point_t upper = lower;
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double x1 = frame.pos.x - frame.width / 2.0;
      const double y1 = frame.pos.y - frame.height / 2.0;
      const double x2 = frame.pos.x + frame.width / 2.0;
      const double y2 = frame.pos.y + frame.height / 2.0;
      lower.x = std::min(lower.x, x1);
      lower.y = std::min(lower.y, y1);
      upper.x = std::max(upper.x, x2);
      upper.y = std::max(upper.y, y2);

      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "Area: " << area << ", frame: ";
      std::cout << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << '\n';
    }
    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Total frame: " << lower.x << ' ' << lower.y << ' ';
    std::cout << upper.x << ' ' << upper.y << '\n';
  }

  void scaleShapes(Shape * const shapes[], std::size_t count, const point_t & pivot, double factor)
  {
    for (std::size_t i = 0; i < count; ++i) {
      Shape & shape = *shapes[i];
      const point_t before = shape.getFrameRect().pos;
      shape.move(pivot);
      const point_t after = shape.getFrameRect().pos;
      const double dx = before.x - after.x;
      const double dy = before.y - after.y;
      shape.scale(factor);
      shape.move(dx * factor, dy * factor);
    }
  }
}

int main()
{
  constexpr double width = 4.0;
  constexpr double height = 2.0;
  constexpr double side = 2.0;
  constexpr merkulov::point_t center{4.0, 2.0};
  constexpr merkulov::point_t a{0.0, 0.0};
  constexpr merkulov::point_t b{6.0, 6.0};
  constexpr merkulov::point_t c{0.0, 6.0};
  constexpr merkulov::point_t d{3.0, 0.0};
  constexpr std::size_t count = 3;
  merkulov::Shape ** shapes = nullptr;
  int status = 0;
  try {
    shapes = new merkulov::Shape *[count]{};
    shapes[0] = new merkulov::Rectangle(width, height, {0.0, 0.0});
    shapes[1] = new merkulov::Square(side, center);
    shapes[2] = new merkulov::Complexquad(a, b, c, d);

    std::cout << std::setprecision(10);
    merkulov::printShapes(shapes, count);

    merkulov::point_t pivot{};
    double factor = 0.0;
    if (merkulov::readScale(pivot, factor)) {
      merkulov::scaleShapes(shapes, count, pivot, factor);
      merkulov::printShapes(shapes, count);
    } else {
      std::cerr << "Expected two finite coordinates and a positive scale factor\n";
      status = 1;
    }
  } catch (const std::exception & error) {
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
