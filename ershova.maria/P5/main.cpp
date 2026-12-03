#include <iostream>

#include "concave.hpp"
#include "ellipse.hpp"
#include "rectangle.hpp"

namespace ershova
{
  void scaleToPoint(Shape *shape, point_t point, double factor)
  {
    const point_t current_center = shape->getFrameRect().pos;

    const double move_x = point.x - current_center.x;
    const double move_y = point.y - current_center.y;

    shape->move(move_x, move_y);

    shape->scale(factor);
    const double return_x = (current_center.x - point.x) * factor;
    const double return_y = (current_center.y - point.y) * factor;
    shape->move(return_x, return_y);
  }
  double getTotalArea(Shape *figures[], int count)
  {
    double total = 0.0;
    for (int i = 0; i < count; ++i)
    {
      total += figures[i]->getArea();
    }
    return total;
  }

  rectangle_t getTotalFrameRect(Shape *figures[], int count)
  {
    const rectangle_t first = figures[0]->getFrameRect();
    double min_x = first.pos.x - (first.width / 2.0);
    double max_x = first.pos.x + (first.width / 2.0);
    double min_y = first.pos.y - (first.height / 2.0);
    double max_y = first.pos.y + (first.height / 2.0);

    for (int i = 0; i < count; i++)
    {
      const rectangle_t frame = figures[i]->getFrameRect();
      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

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
    rectangle_t all_frame = {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
    return all_frame;
  }
  void printFigures(Shape *figures[], int count)
  {
    for (int i = 0; i < count; i++)
    {
      std::cout << "Shape " << i + 1 << ": \n";
      std::cout << "Area: " << figures[i]->getArea() << "\n";

      const rectangle_t rect = figures[i]->getFrameRect();
      std::cout << "Frame Rectangle: \n";
      std::cout << "width: " << rect.width << "\n";
      std::cout << "height: " << rect.height << "\n";
      std::cout << "center: (" << rect.pos.x << ", " << rect.pos.y << ")\n";
    }
    std::cout << "Total Area: " << getTotalArea(figures, count) << "\n";

    rectangle_t total_rect = getTotalFrameRect(figures, count);
    std::cout << "Total Frame Rectangle: \n";
    std::cout << "width: " << total_rect.width << "\n";
    std::cout << "height: " << total_rect.height << "\n";
    std::cout << "center: (" << total_rect.pos.x << ", " << total_rect.pos.y << ")\n";
  }
  void deleteFigures(Shape *figures[], int count)
  {
    for (int i = 0; i < count; ++i)
    {
      delete figures[i];
    }
  }
}
  int main()
  {
    ershova::Shape *figures[]
        = {new ershova::Rectangle({0.0, 0.0}, 6.0, 4.0), new ershova::Ellipse({8.0, 2.0}, 3.0, 2.0),
            new ershova::Concave({0.0, 0.0}, {4.0, 0.0}, {1.0, 1.0}, {0.0, 4.0})};

    const int figure_count = 3;
    std::cout << "Before: \n";
    ershova::printFigures(figures, figure_count);

    std::cout << "Write point (x, y): \n";
    ershova::point_t point;
    double factor = 0.0;
    std::cin >> point.x >> point.y;
    if (std::cin.fail())
    {
      std::cerr << "ERROR: need numbers\n";
      ershova::deleteFigures(figures, figure_count);
      return 1;
    }
    std::cout << "Write factor: \n";
    std::cin >> factor;
    if (std::cin.fail() || factor <= 0.0)
    {
      std::cerr << "ERROR: must be positive number\n";
      ershova::deleteFigures(figures, figure_count);
      return 1;
    }
    for (int i = 0; i < figure_count; ++i)
    {
      ershova::scaleToPoint(figures[i], point, factor);
    }

    std::cout << "After: \n";
    ershova::printFigures(figures, figure_count);
    for (int i = 0; i < figure_count; ++i)
    {
      delete figures[i];
    }
    return 0;
  }
