#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <exception>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/polygon.hpp"
#include "../common/geometry.hpp"

#include "composite-shape.hpp"

const int POINTS_COUNT = 3;

namespace fedorov
{
  void printShape(const fedorov::Shape& shape, const char* const shape_name)
  {
    const fedorov::rectangle_t rect = shape.getFrameRect();
    std::cout << shape_name << "(area=" << shape.getArea() << ", frame=Rectangle(width=" << rect.width
              << ", height=" << rect.height << ", pos=(" << rect.pos.x << ", " << rect.pos.y << "))\n";
  }

  void printShapesStats(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("Shapes count must be at least 1");
    }

    double sum_area = 0;
    point_t* const points = new point_t[shapes.size() * 4];

    rectangle_t rect;

    try
    {
      for (std::size_t i = 0; i < shapes.size(); i++)
      {
        const Shape& shape = shapes.get(i);

        sum_area += shape.getArea();
        rect = shape.getFrameRect();

        points[i * 4] = {rect.pos.x - rect.width / 2, rect.pos.y - rect.height / 2};

        points[i * 4 + 1] = {rect.pos.x - rect.width / 2, rect.pos.y + rect.height / 2};

        points[i * 4 + 2] = {rect.pos.x + rect.width / 2, rect.pos.y - rect.height / 2};

        points[i * 4 + 3] = {rect.pos.x + rect.width / 2, rect.pos.y + rect.height / 2};
      }

      rect = getFrameRectFromPoints(points, shapes.size() * 4);
    }
    catch (...)
    {
      delete[] points;
      throw;
    }

    delete[] points;

    std::cout << "Sum area = " << sum_area << ", shapes frame = Rectangle(width=" << rect.width
              << ", height=" << rect.height << ", pos=(" << rect.pos.x << ", " << rect.pos.y << "))\n";
  }
}

int main()
{
  fedorov::CompositeShape composite_shape;
  try
  {
    composite_shape.append(fedorov::Rectangle({1, 2}, 3, 4));
    composite_shape.append(fedorov::Ellipse({0, 0}, 2, 4));

    fedorov::point_t poly_vertices[POINTS_COUNT] = {{0, 1}, {1, 4}, {3, 2}};
    composite_shape.append(fedorov::Polygon(poly_vertices, POINTS_COUNT));

    fedorov::printShape(composite_shape.get(0), "Rectangle");
    fedorov::printShape(composite_shape.get(1), "Ellipse");
    fedorov::printShape(composite_shape.get(2), "Polygon");

    fedorov::printShapesStats(composite_shape);

    double new_x = 0;
    double new_y = 0;
    double factor = 0;
    if (!(std::cin >> new_x >> new_y >> factor) || factor <= 0)
    {
      std::cerr << "Invalid input for coordinates or scale factor\n";
      return 1;
    }

    const fedorov::point_t rel_point = {new_x, new_y};

    for (std::size_t i = 0; i < composite_shape.size(); i++)
    {
      scaleRelative(&composite_shape.get(i), rel_point, factor);
    }

    fedorov::printShape(composite_shape.get(0), "Rectangle");
    fedorov::printShape(composite_shape.get(1), "Ellipse");
    fedorov::printShape(composite_shape.get(2), "Polygon");

    fedorov::printShapesStats(composite_shape);
  }
  catch (const std::exception& exc)
  {
    std::cerr << exc.what() << "\n";
    return 2;
  }

  return 0;
}
