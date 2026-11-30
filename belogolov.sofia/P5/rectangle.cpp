#include "rectangle.hpp"
#include <stdexcept>

namespace belogolov
{
  Rectangle::Rectangle(const point_t & pos, double width, double height):
    rect_{width, height, pos}
  {
    if (width <= 0 || height <= 0)
    {
      throw std::invalid_argument("ERROR: width and height must be > 0");
    }
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(const point_t & new_pos)
  {
    rect_.pos = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("ERROR: scale factor must be > 0");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }
}
