#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <algorithm>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"
#include "rubber.hpp"
namespace
{
  const double zero = 0.0;
  const double one = 1.0;
  const double two = 2.0;
  const double three = 3.0;
  const double five = 5.0;
  const double six = 6.0;
  const double eight = 8.0;
}

namespace gorkova
{
  constexpr std::size_t SHAPES_COUNT = 3;
  constexpr double Half = 0.5;
  void deleteShapes(Shape** shapes, std::size_t count) noexcept
  {
    if (!shapes)
    {
      return;
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }

  rectangle_t getTotalFrameRect(Shape* const* shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width * Half;
    double max_x = first.pos.x + first.width * Half;
    double min_y = first.pos.y - first.height * Half;
    double max_y = first.pos.y + first.height * Half;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width * Half);
      max_x = std::max(max_x, frame.pos.x + frame.width * Half);
      min_y = std::min(min_y, frame.pos.y - frame.height * Half);
      max_y = std::max(max_y, frame.pos.y + frame.height * Half);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * Half, (min_y + max_y) * Half}};
  }

  void printShapesInfo(Shape* const* shapes, std::size_t count)
  {
    if (shapes == nullptr || count == 0)
    {
      throw std::invalid_argument("gorkova: empty shapes array");
    }

    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;

      std::cout << "Shape " << (i + 1) << ": area = "
                << area
                << ", frame : width: " << frame.width
                << ", height: " << frame.height
                << ", center: (" << frame.pos.x
                << ", " << frame.pos.y << ")\n";
    }

    const rectangle_t total_frame = getTotalFrameRect(shapes, count);
    std::cout << "Total area : " << total_area << "\n";
    std::cout << "Total frame : width: "
              << total_frame.width
              << ", height: " << total_frame.height << ", center: ("
              << total_frame.pos.x << ", " << total_frame.pos.y << ")\n";
  }

  void scaleAtPoint(Shape* shape, const point_t& scale_center, double factor)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("gorkova: shape is nullptr");
    }
    if (!(factor > 0.0))
    {
      throw std::invalid_argument("gorkova: factor must be > 0");
    }

    const point_t f1 = shape->getFrameRect().pos;
    shape->move(scale_center);
    shape->scale(factor);
    const point_t f2 = shape->getFrameRect().pos;
    const double dx = (scale_center.x + (f1.x - scale_center.x) * factor) - f2.x;
    const double dy = (scale_center.y + (f1.y - scale_center.y) * factor) - f2.y;
    shape->move(dx, dy);
  }
}

int main()
{
  gorkova::Shape** shapes = nullptr;
  try
  {
    shapes = new gorkova::Shape*[gorkova::SHAPES_COUNT]{};
    shapes[0] = new gorkova::Rectangle(six, five, {one, two});
    shapes[1] = new gorkova::Xquare(three, {-two, one});
    shapes[2] = new gorkova::Rubber(one, three, {zero, zero}, {one, zero});

    std::cout << "Before scaling\n";
    gorkova::printShapesInfo(shapes, gorkova::SHAPES_COUNT);
    std::cout << "\nEnter scale center (x y) and scale factor: ";
    gorkova::point_t scale_center{};
    double factor = 0.0;
    if (!(std::cin >> scale_center.x >> scale_center.y >> factor))
    {
      std::cerr << "Error: invalid scaling parameters\n";
      gorkova::deleteShapes(shapes, gorkova::SHAPES_COUNT);
      return 1;
    }

    for (std::size_t i = 0; i < gorkova::SHAPES_COUNT; ++i)
    {
      gorkova::scaleAtPoint(shapes[i], scale_center, factor);
    }

    std::cout << "\nAfter scaling\n";
    gorkova::printShapesInfo(shapes, gorkova::SHAPES_COUNT);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    gorkova::deleteShapes(shapes, gorkova::SHAPES_COUNT);
    return 1;
  }

  gorkova::deleteShapes(shapes, gorkova::SHAPES_COUNT);
  return 0;
}
