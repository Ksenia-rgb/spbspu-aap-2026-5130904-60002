#include "square.hpp"

merkulov::Square::Square(double side, const point_t & center):
  rectangle_(side, side, center)
{}

double merkulov::Square::getArea() const
{
  return rectangle_.getArea();
}

merkulov::rectangle_t merkulov::Square::getFrameRect() const
{
  return rectangle_.getFrameRect();
}

void merkulov::Square::move(const point_t & position)
{
  rectangle_.move(position);
}

void merkulov::Square::move(double dx, double dy)
{
  rectangle_.move(dx, dy);
}

void merkulov::Square::scale(double factor)
{
  rectangle_.scale(factor);
}

merkulov::Shape * merkulov::Square::clone() const
{
  return new Square(*this);
}
