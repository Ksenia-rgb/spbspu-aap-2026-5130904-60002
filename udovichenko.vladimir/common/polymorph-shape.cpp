#include "polymorph-shape.hpp"

#include <algorithm>
#include <limits>

namespace udovichenko
{
  PolymorphShape::PolymorphShape(std::size_t capacity):
    CompositeShape(capacity)
  {}

  PolymorphShape::PolymorphShape(IShape *shape):
    CompositeShape(shape)
  {}

  double PolymorphShape::getArea() const noexcept
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size(); i++)
    {
      area += get(i).getArea();
    }
    return area;
  }

  rectangle_t PolymorphShape::getFrameRect() const
  {
    if (empty())
    {
      return {0, 0, {0, 0}};
    }

    double max_x = std::numeric_limits< double >::lowest();
    double max_y = std::numeric_limits< double >::lowest();
    double min_x = std::numeric_limits< double >::max();
    double min_y = std::numeric_limits< double >::max();
    for (std::size_t i = 0; i < size(); i++)
    {
      const rectangle_t frame = get(i).getFrameRect();
      max_x = std::max(max_x, frame.center.x + frame.width / 2);
      max_y = std::max(max_y, frame.center.y + frame.height / 2);
      min_x = std::min(min_x, frame.center.x - frame.width / 2);
      min_y = std::min(min_y, frame.center.y - frame.height / 2);
    }
    return {max_x - min_x, max_y - min_y, {(max_x + min_x) / 2, (max_y + min_y) / 2}};
  }

  void PolymorphShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size(); i++)
    {
      get(i).move(dx, dy);
    }
  }

  void PolymorphShape::move(const point_t &p)
  {
    const point_t center = getFrameRect().center;
    const double dx = p.x - center.x;
    const double dy = p.y - center.y;
    move(dx, dy);
  }

  void PolymorphShape::scaleUnsafely(double factor) noexcept
  {
    const point_t center = getFrameRect().center;
    for (std::size_t i = 0; i < size(); i++)
    {
      IShape &shape = get(i);
      const point_t old_pos = shape.getFrameRect().center;
      IShape::doScale(shape, factor);
      const point_t new_pos = shape.getFrameRect().center;
      const double dx = center.x + (old_pos.x - center.x) * factor - new_pos.x;
      const double dy = center.y + (old_pos.y - center.y) * factor - new_pos.y;
      shape.move(dx, dy);
    }
  }

  IShape *PolymorphShape::clone() const
  {
    return new PolymorphShape(*this);
  }
}
