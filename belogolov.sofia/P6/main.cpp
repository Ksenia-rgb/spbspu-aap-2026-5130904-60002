#include <iostream>
#include <stdexcept>

#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "composite-shape.hpp"

namespace belogolov
{
  const double one = 1.0;
  const double two = 2.0;

  void addShape(CompositeShape & shapes, Shape * shape)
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

  void scaleOfPoint(CompositeShape & shapes, const point_t & point, double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("ERROR: scale factor must be > 0");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const point_t old_center = shapes.get(i).getFrameRect().pos;
      const point_t d = {old_center.x - point.x, old_center.y - point.y};
      const point_t new_center = {point.x + d.x * k, point.y + d.y * k};

      shapes.get(i).move(new_center);
      shapes.get(i).scaleUnsafely(k);
    }
  }

  double totalArea(const CompositeShape & shapes)
  {
    double area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      area += shapes.get(i).getArea();
    }
    return area;
  }

  rectangle_t totalFrameRect(const CompositeShape & shapes)
  {
    if (shapes.empty())
    {
      throw std::runtime_error("ERROR: composite shape is empty");
    }

    const rectangle_t result = shapes.first().getFrameRect();

    point_t max_point = {result.pos.x + result.width / 2, result.pos.y + result.height / 2};
    point_t min_point = {result.pos.x - result.width / 2, result.pos.y - result.height / 2};

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.get(i).getFrameRect();

      const point_t fig_max = {frame.pos.x + frame.width / 2, frame.pos.y + frame.height / 2};
      const point_t fig_min = {frame.pos.x - frame.width / 2, frame.pos.y - frame.height / 2};

      if (fig_max.x > max_point.x)
      {
        max_point.x = fig_max.x;
      }
      if (fig_max.y > max_point.y)
      {
        max_point.y = fig_max.y;
      }
      if (fig_min.x < min_point.x)
      {
        min_point.x = fig_min.x;
      }
      if (fig_min.y < min_point.y)
      {
        min_point.y = fig_min.y;
      }
    }
    const double rec_width = max_point.x - min_point.x;
    const double rec_height = max_point.y - min_point.y;
    const point_t rec_center = {(max_point.x + min_point.x) / 2, (max_point.y + min_point.y) / 2};
    return rectangle_t{rec_width, rec_height, rec_center};
  }

  void printAll(const CompositeShape & shapes)
  {
    std::cout << "total area = " << totalArea(shapes) << '\n';
    const rectangle_t total_frame = totalFrameRect(shapes);
    std::cout << "total frame rectangle: width = " << total_frame.width << ", height = " << total_frame.height;
    std::cout << ", center = (" << total_frame.pos.x << ", " << total_frame.pos.y << ")" << '\n';
  }
}

int main()
{
  belogolov::CompositeShape shapes;
  try
  {
    belogolov::addShape(
        shapes, new belogolov::Rectangle({belogolov::one, belogolov::two}, belogolov::two, belogolov::one));
    belogolov::addShape(
        shapes, new belogolov::Rectangle({belogolov::two, belogolov::one}, belogolov::one, belogolov::two));

    belogolov::addShape(shapes, new belogolov::Square({belogolov::one, belogolov::two}, belogolov::two));
    belogolov::addShape(shapes, new belogolov::Square({belogolov::two, belogolov::one}, belogolov::one));

    belogolov::addShape(
        shapes, new belogolov::Diamond({belogolov::one, belogolov::two}, belogolov::two, belogolov::one));
    belogolov::addShape(
        shapes, new belogolov::Diamond({belogolov::two, belogolov::one}, belogolov::one, belogolov::two));

    belogolov::point_t point{0, 0};
    double k = 0.0;

    std::cout << "Enter the coordinates of the point (x y) and the scale factor k: ";
    if (!(std::cin >> point.x >> point.y >> k))
    {
      throw std::invalid_argument("ERROR: invalid input");
    }

    if (k <= 0)
    {
      throw std::invalid_argument("ERROR: scale factor must be > 0");
    }

    std::cout << "Before scaling:\n";
    belogolov::printAll(shapes);

    std::cout << "\nAfter scaling:\n";
    belogolov::scaleOfPoint(shapes, point, k);
    belogolov::printAll(shapes);
  }
  catch (const std::exception & e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
