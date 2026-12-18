#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

merkulov::Rectangle::Rectangle(double width, double height, const point_t & center):
  frame_{width, height, center}
{
  if (!std::isfinite(width) || !std::isfinite(height) || (width <= 0.0) || (height <= 0.0)) {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

double merkulov::Rectangle::getArea() const
{
  return frame_.width * frame_.height;
}

merkulov::rectangle_t merkulov::Rectangle::getFrameRect() const
{
  return frame_;
}

void merkulov::Rectangle::move(const point_t & position)
{
  frame_.pos = position;
}

void merkulov::Rectangle::move(double dx, double dy)
{
  frame_.pos.x += dx;
  frame_.pos.y += dy;
}

void merkulov::Rectangle::scale(double factor)
{
  if (!std::isfinite(factor) || (factor <= 0.0)) {
    throw std::invalid_argument("Invalid scale factor");
  }
  frame_.width *= factor;
  frame_.height *= factor;
}

merkulov::Shape * merkulov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
