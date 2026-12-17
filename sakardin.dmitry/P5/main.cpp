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
  void scaleShapes(Shape* const shapes[], std::size_t count, const point_t& center, double factor);
}

void geometry::printShapes(Shape* const shapes[], const std::size_t count)
{
  const rectangle_t firstFrame = shapes[0]->getFrameRect();
  constexpr double frame_half_divisor = 2.0;

  double total_area = 0.0;
  double min_x = firstFrame.pos.x - firstFrame.width / frame_half_divisor;
  double max_x = firstFrame.pos.x + firstFrame.width / frame_half_divisor;
  double min_y = firstFrame.pos.y - firstFrame.height / frame_half_divisor;
  double max_y = firstFrame.pos.y + firstFrame.height / frame_half_divisor;

  for (std::size_t i = 0; i < count; i++)
  {
    const Shape* const shape = shapes[i];
    const double area = shape->getArea();
    const rectangle_t frame = shape->getFrameRect();

    std::cout << "Shape " << i + 1 << '\n';
    std::cout << "Area: " << area << '\n';
    std::cout << "Frame rectangle: "
              << "width=" << frame.width << " height=" << frame.height << " center=(" << frame.pos.x << ", "
              << frame.pos.y << ")\n\n";

    total_area += area;

    min_x = std::min(min_x, frame.pos.x - frame.width / frame_half_divisor);
    max_x = std::max(max_x, frame.pos.x + frame.width / frame_half_divisor);
    min_y = std::min(min_y, frame.pos.y - frame.height / frame_half_divisor);
    max_y = std::max(max_y, frame.pos.y + frame.height / frame_half_divisor);
  }

  std::cout << "Total area: " << total_area << '\n';
  std::cout << "Overall frame rectangle: "
            << "width=" << max_x - min_x << " height=" << max_y - min_y << " center=("
            << (min_x + max_x) / frame_half_divisor << ", " << (min_y + max_y) / frame_half_divisor << ")\n\n";
}

void geometry::scaleShapes(Shape* const shapes[], const std::size_t count, const point_t& center, const double factor)
{
  if (!std::isfinite(center.x) || !std::isfinite(center.y) || !std::isfinite(factor) || factor <= 0.0)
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
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;
    constexpr double second_rectangle_width = 3.0;
    constexpr double second_rectangle_height = 1.5;
    constexpr double ellipse_radius_x = 3.0;
    constexpr double ellipse_radius_y = 2.0;
    constexpr double ellipse_center_x = -4.0;
    constexpr double ellipse_center_y = 2.0;
    constexpr double second_ellipse_radius_x = 1.5;
    constexpr double second_ellipse_radius_y = 2.5;
    constexpr double triangle_b_x = 4.0;
    constexpr double triangle_c_x = 2.0;
    constexpr double triangle_c_y = 3.0;

    geometry::Rectangle rectangle(rectangle_width, rectangle_height, {1.0, 0.0});
    geometry::Rectangle rectangle2(second_rectangle_width, second_rectangle_height);

    geometry::Ellipse ellipse(ellipse_radius_x, ellipse_radius_y, {ellipse_center_x, ellipse_center_y});
    geometry::Ellipse ellipse2(second_ellipse_radius_x, second_ellipse_radius_y);

    geometry::Triangle triangle({0.0, 0.0}, {triangle_b_x, 0.0}, {triangle_c_x, triangle_c_y});

    geometry::Shape* shapes[geometry::shapesCount] = {&rectangle, &rectangle2, &ellipse, &ellipse2, &triangle};

    std::cout << "Before scaling:\n\n";
    geometry::printShapes(shapes, geometry::shapesCount);

    geometry::point_t center{};
    double factor = 0.0;

    std::cout << "Enter scaling point (x y) and factor: ";

    if (!(std::cin >> center.x >> center.y >> factor) || !std::isfinite(center.x) || !std::isfinite(center.y)
        || !std::isfinite(factor) || factor <= 0.0)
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
