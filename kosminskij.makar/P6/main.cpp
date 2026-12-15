#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "../common/shape.hpp"
#include "compositeshape.hpp"

namespace
{
  constexpr double two = 2.0;
  constexpr double three = 3.0;
  constexpr double four = 4.0;
  constexpr double five = 5.0;
  constexpr double six = 6.0;

  void appendCheck(kosminskij::CompositeShape& shapes, kosminskij::Shape* shape)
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

  void scaleAtPoint(kosminskij::Shape& shape, kosminskij::point_t anchor, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("factor must be greater than zero");
    }

    const kosminskij::point_t f1 = shape.getFrameRect().pos;
    shape.move(anchor);
    shape.scale(factor);
    const kosminskij::point_t f2 = shape.getFrameRect().pos;

    const double dx = (anchor.x + (f1.x - anchor.x) * factor) - f2.x;
    const double dy = (anchor.y + (f1.y - anchor.y) * factor) - f2.y;
    shape.move(dx, dy);
  }

  kosminskij::rectangle_t getTotalFrameRect(const kosminskij::CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("composite shape is empty");
    }
    const kosminskij::rectangle_t first = shapes.first().getFrameRect();
    double min_x = first.pos.x - first.width / two;
    double max_x = first.pos.x + first.width / two;
    double min_y = first.pos.y - first.height / two;
    double max_y = first.pos.y + first.height / two;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const kosminskij::rectangle_t frame = shapes.at(i).getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / two);
      max_x = std::max(max_x, frame.pos.x + frame.width / two);
      min_y = std::min(min_y, frame.pos.y - frame.height / two);
      max_y = std::max(max_y, frame.pos.y + frame.height / two);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
  }

  void printShapesInfo(const kosminskij::CompositeShape& shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.at(i).getArea();
      total_area += area;
      const kosminskij::rectangle_t frame = shapes.at(i).getFrameRect();

      std::cout << "Shape #" << (i + 1) << ": area = " << area << ", frame = [width: " << frame.width
                << ", height: " << frame.height << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
    }

    const kosminskij::rectangle_t total_frame = getTotalFrameRect(shapes);
    std::cout << "Total area = " << total_area << "\n";
    std::cout << "Total frame = [width: " << total_frame.width << ", height: " << total_frame.height << ", center: ("
              << total_frame.pos.x << ", " << total_frame.pos.y << ")]\n";
  }
}

int main()
{
  try
  {
    kosminskij::CompositeShape composite;
    appendCheck(composite, new kosminskij::Rectangle({1.0, two}, four, three));
    appendCheck(composite, new kosminskij::Rubber({five, five}, 1.0, {five, six}, three));
    appendCheck(composite, new kosminskij::Diamond({-three, 0.0}, six, four));

    std::cout << "--- Before scaling ---\n";
    printShapesInfo(composite);

    std::cout << "\nEnter scale center (x y) and scale factor: ";
    kosminskij::point_t anchor{};
    double factor = 0.0;
    if (!(std::cin >> anchor.x >> anchor.y >> factor))
    {
      std::cerr << "Error: invalid scaling parameters\n";
      return 1;
    }

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      scaleAtPoint(composite.at(i), anchor, factor);
    }

    std::cout << "\n--- After scaling ---\n";
    printShapesInfo(composite);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
