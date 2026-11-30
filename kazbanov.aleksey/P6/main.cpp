#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace kazbanov
{
  namespace
  {
    const double two = 2.0;
    const double three = 3.0;
    const double four = 4.0;
  }
  rectangle_t getTotalFrameRect(const CompositeShape& shapes)
  {
    const rectangle_t first = shapes.first().getFrameRect();
    double left = first.pos.x - first.width / two;
    double right = first.pos.x + first.width / two;
    double bottom = first.pos.y - first.height / two;
    double top = first.pos.y + first.height / two;
    for (size_t i = 1; i < shapes.size(); i++)
    {
      const rectangle_t r = shapes.get(i).getFrameRect();
      left = std::min(left, r.pos.x - r.width / two);
      right = std::max(right, r.pos.x + r.width / two);
      bottom = std::min(bottom, r.pos.y - r.height / two);
      top = std::max(top, r.pos.y + r.height / two);
    }
    return {right - left, top - bottom, {(left + right) / two, (bottom + top) / two}};
  }

  void printFrame(const rectangle_t& r)
  {
    std::cout << "width = " << r.width << ", height = " << r.height << " center = (" << r.pos.x << ", " << r.pos.y
              << ")";
  }

  void printInfo(const CompositeShape& shapes)
  {
    double total = 0;
    for (size_t i = 0; i < shapes.size(); i++)
    {
      const double area = shapes.get(i).getArea();
      total += area;
      std::cout << "Shape " << i + 1 << ": area = " << area << ", frame: ";
      printFrame(shapes.get(i).getFrameRect());
      std::cout << "\n";
    }
    std::cout << "Total area: " << total << "\n";
    std::cout << "Total frame: ";
    printFrame(getTotalFrameRect(shapes));
    std::cout << "\n";
  }

  void scaleShapes(CompositeShape& shapes, const point_t& pos, double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("factor must be greater than 0.");
    }
    for (size_t i = 0; i < shapes.size(); i++)
    {
      Shape& shape = shapes.get(i);
      const point_t center = shape.getFrameRect().pos;
      shape.move(pos);
      const point_t new_center = shape.getFrameRect().pos;
      const double dx = center.x - new_center.x;
      const double dy = center.y - new_center.y;
      shape.scale(factor);
      shape.move(dx * factor, dy * factor);
    }
  }
}

int main()
{
  using namespace kazbanov;

  try
  {
    CompositeShape shapes;
    shapes.append(new Rectangle{four, two, {0.0, 0.0}});
    shapes.append(new Rectangle{{-three, -1.0}, {-1.0, two}});
    shapes.append(new Diamond{two, four, {0.0, 0.0}});
    shapes.append(new Ellipse{three, 1.0, {-four, 1.0}});

    std::cout << "Before scaling:\n";
    printInfo(shapes);

    point_t pos{};
    double factor = 0.0;
    if (!(std::cin >> pos.x >> pos.y >> factor))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }

    scaleShapes(shapes, pos, factor);

    std::cout << "After scaling:\n";
    printInfo(shapes);
  }
  catch (std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
