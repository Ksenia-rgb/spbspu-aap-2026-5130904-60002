#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "bubble.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "xquare.hpp"

namespace bikina
{
  rectangle_t getAllFrameRect(const Shape* const* shapes, size_t count)
  {
    if (!shapes || count == 0)
    {
      throw std::invalid_argument("Empty shapes array");
    }
    if (!shapes[0])
    {
      throw std::invalid_argument("Null shape pointer");
    }

    const double divisor = 2.0;
    rectangle_t rect = shapes[0]->getFrameRect();
    double min_x = rect.pos.x - rect.width / divisor;
    double max_x = rect.pos.x + rect.width / divisor;
    double min_y = rect.pos.y - rect.height / divisor;
    double max_y = rect.pos.y + rect.height / divisor;

    for (size_t i = 1; i < count; i++)
    {
      if (!shapes[i])
      {
        throw std::invalid_argument("Null shape pointer");
      }
      rect = shapes[i]->getFrameRect();
      const double left = rect.pos.x - rect.width / divisor;
      const double right = rect.pos.x + rect.width / divisor;
      const double bottom = rect.pos.y - rect.height / divisor;
      const double top = rect.pos.y + rect.height / divisor;

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }
    return {max_x - min_x, max_y - min_y,
      {(min_x + max_x) / divisor, (min_y + max_y) / divisor}};
  }

  void printShapes(const Shape* const* shapes, size_t count)
  {
    if (!shapes || count == 0)
    {
      throw std::invalid_argument("Empty shapes array");
    }

    double result = 0.0;
    for (size_t i = 0; i < count; i++)
    {
      if (!shapes[i])
      {
        throw std::invalid_argument("Null shape pointer");
      }
      const rectangle_t rect = shapes[i]->getFrameRect();
      const double area = shapes[i]->getArea();
      std::cout << "Area: " << area << " ";
      std::cout << "Bounding rectangle: width = " << rect.width;
      std::cout << ", height = " << rect.height;
      std::cout << ", center = (" << rect.pos.x << ", ";
      std::cout << rect.pos.y << ")\n";

      result += area;
    }

    const rectangle_t all_rect = getAllFrameRect(shapes, count);
    std::cout << "All area: " << result << "\n";
    std::cout << "Bounding rectangle: width = " << all_rect.width;
    std::cout << ", height = " << all_rect.height;
    std::cout << ", center = (" << all_rect.pos.x;
    std::cout << ", " << all_rect.pos.y << ")\n";
  }

  void scaleShapes(Shape** shapes, size_t count, double factor, const point_t& scale_center)
  {
    if (!shapes || count == 0)
    {
      throw std::invalid_argument("Empty shapes array");
    }
    if (!std::isfinite(factor) || factor <= 0.0 ||
        !std::isfinite(scale_center.x) || !std::isfinite(scale_center.y))
    {
      throw std::invalid_argument("Incorrect scaling parameters");
    }

    for (size_t i = 0; i < count; i++)
    {
      if (!shapes[i])
      {
        throw std::invalid_argument("Null shape pointer");
      }

      const point_t old_frame_center = shapes[i]->getFrameRect().pos;
      shapes[i]->move({0.0, 0.0});
      const point_t frame_offset = shapes[i]->getFrameRect().pos;
      const point_t old_shape_center{
        old_frame_center.x - frame_offset.x,
        old_frame_center.y - frame_offset.y};
      shapes[i]->move(old_shape_center);

      const point_t new_shape_center{
        scale_center.x + (old_shape_center.x - scale_center.x) * factor,
        scale_center.y + (old_shape_center.y - scale_center.y) * factor};

      shapes[i]->scale(factor);
      shapes[i]->move(new_shape_center);
    }
  }

  void deleteShapes(Shape** shapes, size_t count)
  {
    if (!shapes)
    {
      return;
    }
    for (size_t i = 0; i < count; i++)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }
}

int main()
{
  const size_t count = 3;
  bikina::Shape* shapes[count]{};
  try
  {
    const double rect_w = 10.0;
    const double rect_h = 5.0;
    const bikina::point_t rect_pos{0.0, 0.0};

    const double xquare_diagonal = 6.0;
    const bikina::point_t xquare_pos{12.0, 0.0};

    const double bubble_radius = 5.0;
    const bikina::point_t bubble_circle_pos{-5.0, -5.0};
    const bikina::point_t bubble_figure_pos{-4.0, -5.0};

    shapes[0] = new bikina::Rectangle(rect_w, rect_h, rect_pos);
    shapes[1] = new bikina::Xquare(xquare_diagonal, xquare_pos);
    shapes[2] = new bikina::Bubble(bubble_radius, bubble_circle_pos, bubble_figure_pos);

    std::cout << "Before scaling:\n";
    bikina::printShapes(shapes, count);

    double factor = 1.0;
    bikina::point_t scale_center{0.0, 0.0};
    if (!(std::cin >> scale_center.x >> scale_center.y >> factor) ||
        !std::isfinite(scale_center.x) || !std::isfinite(scale_center.y) ||
        !std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Incorrect input!!!");
    }

    std::cout << "\nScaling by factor " << factor << "\n\n";
    bikina::scaleShapes(shapes, count, factor, scale_center);

    std::cout << "After scaling:\n";
    bikina::printShapes(shapes, count);

    bikina::deleteShapes(shapes, count);
  }
  catch (const std::exception& e)
  {
    bikina::deleteShapes(shapes, count);
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
