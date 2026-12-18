#include "group.hpp"
#include <cstddef>
#include <base-types.hpp>
#include <cmath>
#include <stdexcept>
#include <geometry.hpp>

bykov::Shape* bykov::Group::clone() const
{
  return new Group(*this);
}

double bykov::Group::getArea() const
{
  double area = 0.0;
  for (std::size_t i = 0; i < size(); ++i)
  {
    area += get(i).getArea();
  }
  if (!std::isfinite(area))
  {
    throw std::overflow_error("Total area overflows");
  }
  return area;
}

bykov::rectangle_t bykov::Group::getFrameRect() const
{
  return getTotalFrame(data(), size());
}

void bykov::Group::move(point_t position)
{
  const point_t center = getFrameRect().pos;
  move(position.x - center.x, position.y - center.y);
}

void bykov::Group::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size(); ++i)
  {
    get(i).move(dx, dy);
  }
}

void bykov::Group::scaleUnsafely(double factor)
{
  scaleShapes(data(), size(), getFrameRect().pos, factor);
}
