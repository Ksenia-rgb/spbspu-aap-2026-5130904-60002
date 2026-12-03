#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "ellipse.hpp"
#include "triangle.hpp"

namespace geometry
{
  constexpr std::size_t shapesCount = 5;

  void printShapes(Shape* const shapes[], std::size_t count);
  void scaleShapes(
    Shape* const shapes[],
    std::size_t count,
    const point_t& center,
    double factor);
}

void geometry::printShapes(Shape* const shapes[], const std::size_t count)
{
  const rectangle_t firstFrame = shapes[0]->getFrameRect();

  double totalArea = 0.0;
  double minX = firstFrame.pos.x - firstFrame.width / 2.0;
  double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
  double minY = firstFrame.pos.y - firstFrame.height / 2.0;
  double maxY = firstFrame.pos.y + firstFrame.height / 2.0;

  for (std::size_t i = 0; i < count; i++)
  {
    const Shape* shape = shapes[i];
    const double area = shape->getArea();
    const rectangle_t frame = shape->getFrameRect();

    std::cout << "Shape " << i + 1 << '\n';
    std::cout << "Area: " << area << '\n';
    std::cout << "Frame rectangle: "
      << "width=" << frame.width
      << " height=" << frame.height
      << " center=(" << frame.pos.x << ", "
      << frame.pos.y << ")\n\n";

    totalArea += area;

    minX = std::min(minX, frame.pos.x - frame.width / 2.0);
    maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
    minY = std::min(minY, frame.pos.y - frame.height / 2.0);
    maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
  }

  std::cout << "Total area: " << totalArea << '\n';
  std::cout << "Overall frame rectangle: "
    << "width=" << maxX - minX
    << " height=" << maxY - minY
    << " center=(" << (minX + maxX) / 2.0
    << ", " << (minY + maxY) / 2.0 << ")\n\n";
}

void geometry::scaleShapes(
  Shape* const shapes[],
  const std::size_t count,
  const point_t& center,
  const double factor)
{
  if (!std::isfinite(center.x) || !std::isfinite(center.y) ||
    !std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scaling parameters");
  }

  for (std::size_t i = 0; i < count; i++)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();

    shapes[i]->move(center);

    const rectangle_t newFrame = shapes[i]->getFrameRect();

    const double dx = newFrame.pos.x - frame.pos.x;
    const double dy = newFrame.pos.y - frame.pos.y;

    shapes[i]->scale(factor);
    shapes[i]->move(-dx * factor, -dy * factor);
  }
}

int main()
{
  try
  {
    geometry::Rectangle rectangle(4.0, 2.0, { 1.0, 0.0 });
    geometry::Rectangle rectangle2(3.0, 1.5);

    geometry::Ellipse ellipse(3.0, 2.0, { -4.0, 2.0 });
    geometry::Ellipse ellipse2(1.5, 2.5);

    geometry::Triangle triangle(
      { 0.0, 0.0 },
      { 4.0, 0.0 },
      { 2.0, 3.0 }
    );

    geometry::Shape* shapes[geometry::shapesCount] = {
      &rectangle,
      &rectangle2,
      &ellipse,
      &ellipse2,
      &triangle
    };

    std::cout << "Before scaling:\n\n";
    geometry::printShapes(shapes, geometry::shapesCount);

    geometry::point_t center{};
    double factor = 0.0;

    std::cout << "Enter scaling point (x y) and factor: ";

    if (!(std::cin >> center.x >> center.y >> factor) ||
      !std::isfinite(center.x) || !std::isfinite(center.y) ||
      !std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    geometry::scaleShapes(shapes, geometry::shapesCount, center, factor);

    std::cout << "\nAfter scaling:\n\n";
    geometry::printShapes(shapes, geometry::shapesCount);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
