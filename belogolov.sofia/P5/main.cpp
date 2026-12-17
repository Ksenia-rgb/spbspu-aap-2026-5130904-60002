#include <iostream>
#include <stdexcept>

#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/diamond.hpp"

namespace belogolov
{
  const std::size_t arrSize = 6;

  void scaleOfPoint(Shape ** figures, point_t point, double k, std::size_t size)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("ERROR: scale factor must be > 0");
    }

    for (std::size_t i = 0; i < size; ++i)
    {
      const point_t old_center = figures[i]->getFrameRect().pos;
      const point_t d = {old_center.x - point.x, old_center.y - point.y};
      const point_t new_center = {point.x + d.x * k, point.y + d.y * k};

      figures[i]->move(new_center);
      figures[i]->scaleUnsafely(k);
    }
  }

  double totalArea(Shape ** figures, std::size_t size)
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
      area += figures[i]->getArea();
    }
    return area;
  }

  rectangle_t totalFrameRect(Shape ** figures, std::size_t size)
  {
    const rectangle_t result = figures[0]->getFrameRect();

    point_t max_point = {result.pos.x + result.width / 2, result.pos.y + result.height / 2};
    point_t min_point = {result.pos.x - result.width / 2, result.pos.y - result.height / 2};

    for (std::size_t i = 1; i < size; ++i)
    {
      const rectangle_t frame = figures[i]->getFrameRect();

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

  void printAll(Shape ** figures, std::size_t size)
  {
    for (std::size_t i = 0; i < size; ++i)
    {
      std::cout << "figure number " << i + 1 << ": ";
      std::cout << "area = " << figures[i]->getArea() << ", ";

      const rectangle_t frame_rect = figures[i]->getFrameRect();
      std::cout << "frame rectangle: width = " << frame_rect.width << ", height = " << frame_rect.height;
      std::cout << ", center = (" << frame_rect.pos.x << ", " << frame_rect.pos.y << ")" << '\n';
    }
    std::cout << "total area = " << totalArea(figures, size) << '\n';
    const rectangle_t total_frame = totalFrameRect(figures, size);
    std::cout << "total frame rectangle: width = " << total_frame.width << ", height = " << total_frame.height;
    std::cout << ", center = (" << total_frame.pos.x << ", " << total_frame.pos.y << ")" << '\n';
  }

  void deleteAll(Shape ** figures, std::size_t size)
  {
    for (std::size_t i = 0; i < size; ++i)
    {
      delete figures[i];
    }
  }
}

int main()
{
  belogolov::Shape * figures[belogolov::arrSize] = {};
  const size_t last = belogolov::arrSize - 1;
  try
  {
    figures[0] = new belogolov::Rectangle({1, 2}, 3, 4);
    figures[1] = new belogolov::Rectangle({4, 3}, 2, 1);

    figures[2] = new belogolov::Square({1, 2}, 3);
    figures[3] = new belogolov::Square({3, 2}, 1);

    figures[4] = new belogolov::Diamond({1, 2}, 3, 4);
    figures[last] = new belogolov::Diamond({4, 3}, 2, 1);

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
    belogolov::printAll(figures, belogolov::arrSize);

    std::cout << "\nAfter scaling:\n";
    belogolov::scaleOfPoint(figures, point, k, belogolov::arrSize);
    belogolov::printAll(figures, belogolov::arrSize);
  }
  catch (const std::exception & e)
  {
    std::cerr << e.what() << '\n';
    belogolov::deleteAll(figures, belogolov::arrSize);
    return 1;
  }

  belogolov::deleteAll(figures, belogolov::arrSize);

  return 0;
}
