#include "concave.hpp"

namespace ershova
{
  const double NUM2 = 2.0;
  double cross(point_t a, point_t b, point_t c)
  {
    return (b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x);
  }

  Concave::Concave(point_t a, point_t b, point_t c, point_t d):
    points_{a, b, c, d},
    concave_id_(0)
  {
    findConcaveV();
  }

  void Concave::findConcaveV()
  {
    const double first_cross = cross(points_[0], points_[1], points_[2]);
    int sign = 0;
    if (first_cross >= 0.0)
    {
      sign = 1;
    }
    else
    {
      sign = -1;
    }
    concave_id_ = 0;

    for (int i = 0; i < 4; ++i)
    {
      const int next = (i + 1) % 4;
      const int after_next = (i + 2) % 4;
      const double cur_cross = cross(points_[i], points_[next], points_[after_next]);

      if (cur_cross * sign < 0.0)
      {
        concave_id_ = next;
        return;
      }
    }
  }

  double Concave::getArea() const
  {
    double twice_area = 0.0;

    for (int i = 0; i < 4; ++i)
    {
      const int next = (i + 1) % 4;
      twice_area += points_[i].x * points_[next].y - points_[next].x * points_[i].y;
    }
    if (twice_area < 0.0)
    {
      twice_area = -twice_area;
    }
    return twice_area / NUM2;
  }
  rectangle_t Concave::getFrameRect() const
  {
    double min_x = points_[0].x;
    double max_x = points_[0].x;
    double min_y = points_[0].y;
    double max_y = points_[0].y;

    for (int i = 1; i < 4; ++i)
    {
      if (points_[i].x < min_x)
      {
        min_x = points_[i].x;
      }
      if (points_[i].x > max_x)
      {
        max_x = points_[i].x;
      }
      if (points_[i].y < min_y)
      {
        min_y = points_[i].y;
      }
      if (points_[i].y > max_y)
      {
        max_y = points_[i].y;
      }
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / NUM2, (min_y + max_y) / NUM2}};
  }
  void Concave::move(point_t point)
  {
    const double dx = point.x - points_[concave_id_].x;
    const double dy = point.y - points_[concave_id_].y;
    move(dx, dy);
  }
  void Concave::move(double dx, double dy)
  {
    for (int i = 0; i < 4; ++i)
    {
      points_[i].x += dx;
      points_[i].y += dy;
    }
  }
  void Concave::scale(double factor)
  {
    const point_t center = getCenter();

    for (int i = 0; i < 4; ++i)
    {
      points_[i].x = center.x + (points_[i].x - center.x) * factor;
      points_[i].y = center.y + (points_[i].y - center.y) * factor;
    }
  }
  point_t Concave::getCenter() const
  {
    return points_[concave_id_];
  }
  Shape* Concave::clone() const
  {
    return new Concave(*this);
  }
}
