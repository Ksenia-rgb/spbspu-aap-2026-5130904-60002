#include <iostream>
#include <algorithm>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/bubble.hpp"
#include "../common/complexquad.hpp"
#include "composite-shape.hpp"

namespace
{
  const double zero = 0.0;
  const double half = 0.5;
  const double two = 2.0;
  const double three = 3.0;
  const double four = 4.0;
  const double twelve = 12.0;
  const double twenty = 20.0;
}

namespace budakov
{
  const int SIZE = 3;

  void freeShapes(Shape** arr, int size)
  {
    for (int i = 0; i < size; i++)
    {
      delete arr[i];
      arr[i] = nullptr;
    }
    delete[] arr;
    arr = nullptr;
  }

  double getSumArea(budakov::CompositeShape& shapes, int size)
  {
    double sum_area = 0;

    for (int i = 0; i < size; i++)
    {
      sum_area += shapes.at(i).getArea();
    }
    return sum_area;
  }

  rectangle_t getSumFrameRect(budakov::CompositeShape& shapes, int size)
  {
    double min_x = shapes.first().getFrameRect().pos.x - half * shapes.first().getFrameRect().width;
    double max_x = shapes.first().getFrameRect().pos.x + half * shapes.first().getFrameRect().width;
    double min_y = shapes.first().getFrameRect().pos.y - half * shapes.first().getFrameRect().height;
    double max_y = shapes.first().getFrameRect().pos.y + half * shapes.first().getFrameRect().height;

    for (int i = 0; i < size; i++)
    {
      const double cmin_x = shapes.at(i).getFrameRect().pos.x - half * shapes.at(i).getFrameRect().width;
      const double cmax_x = shapes.at(i).getFrameRect().pos.x + half * shapes.at(i).getFrameRect().width;
      const double cmin_y = shapes.at(i).getFrameRect().pos.y - half * shapes.at(i).getFrameRect().height;
      const double cmax_y = shapes.at(i).getFrameRect().pos.y + half * shapes.at(i).getFrameRect().height;

      min_x = std::min(cmin_x, min_x);
      max_x = std::max(cmax_x, max_x);
      min_y = std::min(cmin_y, min_y);
      max_y = std::max(cmax_y, max_y);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;

    return {width, height, {half * (min_x + max_x), half * (min_y + max_y)}};
  }

  void scaleFromPoint(Shape& shape, const point_t& point, double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Wrong factor\n");
    }

    const budakov::point_t frame1 = shape.getFrameRect().pos;
    shape.move(point);
    shape.scale(factor);
    const budakov::point_t frame2 = shape.getFrameRect().pos;

    const double dx = (point.x + (frame1.x - point.x) * factor) - frame2.x;
    const double dy = (point.y + (frame1.y - point.y) * factor) - frame2.y;
    shape.move(dx, dy);
  }

  void printShapes(budakov::CompositeShape& shapes, size_t size)
  {
    for (size_t i = 0; i < size; i++)
    {
      std::cout << i + 1 << ") Area: " << shapes.at(i).getArea() << "\n";
    }
    std::cout << "Sum area: " << getSumArea(shapes, size) << "\n";

    for (size_t i = 0; i < size; i++)
    {
      const rectangle_t rect = shapes.at(i).getFrameRect();
      std::cout << "Frame Rectangles: \n";
      std::cout << i + 1 << ") Height: " << rect.height << ", Width: " << rect.width;
      std::cout << ", Center: " << rect.pos.x << " " << rect.pos.y << "\n";
    }
    const rectangle_t sum_rect = getSumFrameRect(shapes, size);
    std::cout << "Sum Frame Rectangle: \n";
    std::cout << "Height: " << sum_rect.height << ", Width: " << sum_rect.width << ", Center: " << sum_rect.pos.x;
    std::cout << " " << sum_rect.pos.y << "\n";
  }
}

int main()
{
  budakov::CompositeShape my_shapes;

  try
  {
    my_shapes.append(new budakov::Rectangle(twelve, twenty, {two, two}));
    my_shapes.append(new budakov::Bubble(three, {three, three}, {four, three}));
    my_shapes.append(new budakov::Complexquad({zero, zero}, {four, four}, {four, zero}, {zero, four}));

    std::cout << "~~~~ Before ~~~~\n";
    budakov::printShapes(my_shapes, my_shapes.size());

    std::cout << "\nEnter parameters (x, y, k) for scaling: ";
    budakov::point_t point{};
    double factor = 0.0;
    if (!(std::cin >> point.x >> point.y >> factor))
    {
      throw std::invalid_argument("Wrong parameters\n");
    }

    for (size_t i = 0; i < my_shapes.size(); i++)
    {
      budakov::scaleFromPoint(my_shapes.at(i), point, factor);
    }

    std::cout << "\n~~~~ After ~~~~\n";
    budakov::printShapes(my_shapes, my_shapes.size());
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what();

    return 1;
  }

  return 0;
}
