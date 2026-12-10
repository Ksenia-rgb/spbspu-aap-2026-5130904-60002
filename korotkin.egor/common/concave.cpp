#include "concave.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  const int REFLEX_COUNT = 1;
  const double HALF = 0.5;
}

namespace korotkin
{
  double Concave::cross(point_t a, point_t b, point_t c) const
  {
    return (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
  }

  Concave::Concave(point_t a, point_t b, point_t c, point_t d):
    vertices_{a, b, c, d}
  {
    if (getReflexIndex() == VERTICES_NUMBER)
    {
      throw std::invalid_argument("ERROR: vertices must form a valid concave quadrilateral");
    }
  }

  std::size_t Concave::getReflexIndex() const
  {
    double turns[VERTICES_NUMBER] = {};
    std::size_t positive = 0;
    std::size_t negative = 0;

    for (std::size_t i = 0; i < VERTICES_NUMBER; i++)
    {
      const std::size_t mid = (i + 1) % VERTICES_NUMBER;
      const std::size_t last = (mid + 1) % VERTICES_NUMBER;

      turns[mid] = cross(vertices_[i], vertices_[mid], vertices_[last]);

      if (turns[mid] == 0)
      {
        return VERTICES_NUMBER;
      }
      if (turns[mid] > 0)
      {
        positive++;
      }
      else
      {
        negative++;
      }
    }

    if (positive != REFLEX_COUNT && negative != REFLEX_COUNT)
    {
      return VERTICES_NUMBER;
    }

    const bool reflex_positive = (positive == REFLEX_COUNT);
    for (std::size_t i = 0; i < VERTICES_NUMBER; i++)
    {
      if ((turns[i] > 0) == reflex_positive)
      {
        return i;
      }
    }

    return VERTICES_NUMBER;
  }

  Concave *Concave::clone() const
  {
    return new Concave(*this);
  }

  double Concave::getArea() const
  {
    double sum = 0;

    for (std::size_t i = 0; i < VERTICES_NUMBER; i++)
    {
      const std::size_t j = (i + 1) % VERTICES_NUMBER;
      sum += vertices_[i].x * vertices_[j].y - vertices_[j].x * vertices_[i].y;
    }

    const double area = std::abs(sum) * HALF;

    return area;
  }

  rectangle_t Concave::getFrameRect() const
  {
    double min_x = vertices_[0].x;
    double max_x = vertices_[0].x;
    double min_y = vertices_[0].y;
    double max_y = vertices_[0].y;

    for (std::size_t i = 1; i < VERTICES_NUMBER; i++)
    {
      if (vertices_[i].x < min_x)
      {
        min_x = vertices_[i].x;
      }

      if (vertices_[i].x > max_x)
      {
        max_x = vertices_[i].x;
      }

      if (vertices_[i].y < min_y)
      {
        min_y = vertices_[i].y;
      }
      if (vertices_[i].y > max_y)
      {
        max_y = vertices_[i].y;
      }
    }

    const double center_x = (min_x + max_x) / 2;
    const double center_y = (min_y + max_y) / 2;

    return rectangle_t{max_x - min_x, max_y - min_y, point_t{center_x, center_y}};
  }

  void Concave::move(point_t p)
  {
    const point_t center = vertices_[getReflexIndex()];
    move(p.x - center.x, p.y - center.y);
  }

  void Concave::move(double x, double y)
  {
    for (std::size_t i = 0; i < VERTICES_NUMBER; i++)
    {
      vertices_[i].x += x;
      vertices_[i].y += y;
    }
  }

  void Concave::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("ERROR: scale must be positive");
    }

    const point_t center = vertices_[getReflexIndex()];
    for (std::size_t i = 0; i < VERTICES_NUMBER; i++)
    {
      vertices_[i].x = center.x + (vertices_[i].x - center.x) * k;
      vertices_[i].y = center.y + (vertices_[i].y - center.y) * k;
    }
  }
}

