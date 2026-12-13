#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <algorithm>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/rubber.hpp"
#include "composite-shape.hpp"

namespace
{
  const double zero = 0.0;
  const double one = 1.0;
  const double two = 2.0;
  const double three = 3.0;
  const double four = 4.0;
  const double five = 5.0;
  const double six = 6.0;
  const double Half = 0.5;

  void printShapeInfo(const gorkova::Shape& shape, std::size_t index)
  {
    const double area = shape.getArea();
    const gorkova::rectangle_t frame = shape.getFrameRect();
    std::cout << "Shape #" << (index + 1) << ": area = " << area << ", frame : width: " << frame.width
              << ", height: " << frame.height << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  gorkova::rectangle_t getTotalFrameRect(const gorkova::CompositeShape& composite)
  {
    if (composite.empty())
    {
      return {zero, zero, {zero, zero}};
    }

    const gorkova::rectangle_t first = composite.at(0).getFrameRect();
    double min_x = first.pos.x - first.width * Half;
    double max_x = first.pos.x + first.width * Half;
    double min_y = first.pos.y - first.height * Half;
    double max_y = first.pos.y + first.height * Half;

    for (std::size_t i = 1; i < composite.size(); ++i)
    {
      const gorkova::rectangle_t frame = composite.at(i).getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width * Half);
      max_x = std::max(max_x, frame.pos.x + frame.width * Half);
      min_y = std::min(min_y, frame.pos.y - frame.height * Half);
      max_y = std::max(max_y, frame.pos.y + frame.height * Half);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * Half, (min_y + max_y) * Half}};
  }

  void printShapesInfo(const gorkova::CompositeShape& composite)
  {
    if (composite.empty())
    {
      throw std::invalid_argument("gorkova: empty composite shape");
    }

    double total_area = zero;
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      printShapeInfo(composite.at(i), i);
      total_area += composite.at(i).getArea();
    }

    const gorkova::rectangle_t total_frame = getTotalFrameRect(composite);
    std::cout << "Total area : " << total_area << "\n";
    std::cout << "Total frame : width: " << total_frame.width << ", height: " << total_frame.height << ", center: ("
              << total_frame.pos.x << ", " << total_frame.pos.y << ")\n";
  }

  void scaleAtPoint(gorkova::Shape& shape, const gorkova::point_t& scale_center, double factor)
  {
    if (!(factor > zero))
    {
      throw std::invalid_argument("gorkova: factor must be > 0");
    }

    const gorkova::point_t f1 = shape.getFrameRect().pos;
    shape.move(scale_center);
    shape.scale(factor);
    const gorkova::point_t f2 = shape.getFrameRect().pos;
    const double dx = (scale_center.x + (f1.x - scale_center.x) * factor) - f2.x;
    const double dy = (scale_center.y + (f1.y - scale_center.y) * factor) - f2.y;
    shape.move(dx, dy);
  }
  void appendShapeSafe(gorkova::CompositeShape& composite, gorkova::Shape* shape)
  {
    try
    {
      composite.append(shape);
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
    gorkova::CompositeShape composite;

    appendShapeSafe(composite, new gorkova::Rectangle(six, five, {one, two}));
    appendShapeSafe(composite, new gorkova::Xquare(three, {-two, one}));
    appendShapeSafe(composite, new gorkova::Rubber(one, three, {zero, zero}, {one, zero}));

    std::cout << "Before scaling\n";
    printShapesInfo(composite);

    std::cout << "\nEnter scale center (x y) and scale factor: ";
    gorkova::point_t scale_center{};
    double factor = zero;

    if (!(std::cin >> scale_center.x >> scale_center.y >> factor))
    {
      std::cerr << "Error: invalid scaling parameters\n";
      return 1;
    }

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      scaleAtPoint(composite.at(i), scale_center, factor);
    }

    std::cout << "\nAfter scaling\n";
    printShapesInfo(composite);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
