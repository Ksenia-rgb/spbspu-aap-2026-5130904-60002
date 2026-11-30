#include "square.hpp"
#include <stdexcept>

namespace belogolov
{
  Square::Square(const point_t & pos, double side):
    rect_{side, side, pos}
  {
    if (side <= 0)
    {
      throw std::invalid_argument("ERROR: side must be > 0");
    }
  }

  double Square::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Square::getFrameRect() const
  {
    return rect_;
  }

  void Square::move(const point_t & new_pos)
  {
    rect_.pos = new_pos;
  }

  void Square::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Square::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("ERROR: scale factor must be > 0");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }
}
