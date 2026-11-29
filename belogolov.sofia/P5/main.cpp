#include <iostream>
#include <stdexcept>

#include "shape.hpp"
#include "rectangle.hpp"
#include "square.hpp"
#include "diamond.hpp"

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
      point_t oldCenter = figures[i]->getFrameRect().pos;
      point_t d = {oldCenter.x - point.x, oldCenter.y - point.y};
      point_t newCenter = {point.x + d.x * k, point.y + d.y * k};

      figures[i]->move(newCenter);
      figures[i]->scale(k);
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
    rectangle_t result = figures[0]->getFrameRect();

    point_t maxPoint = {result.pos.x + result.width / 2, result.pos.y + result.height / 2};
    point_t minPoint = {result.pos.x - result.width / 2, result.pos.y - result.height / 2};

    for (std::size_t i = 1; i < size; ++i)
    {
      rectangle_t figureFrameRect = figures[i]->getFrameRect();

      point_t figureMaxPoint = {
        figureFrameRect.pos.x + figureFrameRect.width / 2,
        figureFrameRect.pos.y + figureFrameRect.height / 2
      };
      point_t figureMinPoint = {
        figureFrameRect.pos.x - figureFrameRect.width / 2,
        figureFrameRect.pos.y - figureFrameRect.height / 2
      };

      if (figureMaxPoint.x > maxPoint.x)
      {
        maxPoint.x = figureMaxPoint.x;
      }
      if (figureMaxPoint.y > maxPoint.y)
      {
        maxPoint.y = figureMaxPoint.y;
      }
      if (figureMinPoint.x < minPoint.x)
      {
        minPoint.x = figureMinPoint.x;
      }
      if (figureMinPoint.y < minPoint.y)
      {
        minPoint.y = figureMinPoint.y;
      }
    }
    return rectangle_t{
      maxPoint.x - minPoint.x,
      maxPoint.y - minPoint.y,
      {(maxPoint.x + minPoint.x) / 2, (maxPoint.y + minPoint.y) / 2}
    };
  }

  void printAll(Shape ** figures, std::size_t size)
  {
    for (std::size_t i = 0; i < size; ++i)
    {
      std::cout << "figure number " << i + 1 << ": ";
      std::cout << "area = " << figures[i]->getArea() << ", ";

      rectangle_t frameRect = figures[i]->getFrameRect();
      std::cout << "frame rectangle: width = " << frameRect.width << ", height = " << frameRect.height;
      std::cout << ", center = (" << frameRect.pos.x << ", " << frameRect.pos.y << ")" << '\n';
    }
    std::cout << "total area = " << totalArea(figures, size) << '\n';
    rectangle_t totalFrame = totalFrameRect(figures, size);
    std::cout << "total frame rectangle: width = " << totalFrame.width << ", height = " << totalFrame.height;
    std::cout << ", center = (" << totalFrame.pos.x << ", " << totalFrame.pos.y << ")" << '\n';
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
  try
  {
    figures[0] = new belogolov::Rectangle({1, 2}, 4, 5);
    figures[1] = new belogolov::Rectangle({3, 4}, 6, 7);

    figures[2] = new belogolov::Square({5, 6}, 4);
    figures[3] = new belogolov::Square({7, 8}, 5);

    figures[4] = new belogolov::Diamond({9, 10}, 6, 4);
    figures[5] = new belogolov::Diamond({11, 12}, 1, 2);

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
