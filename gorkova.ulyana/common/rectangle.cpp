#include "rectangle.hpp"
#include <stdexcept>

namespace gorkova
{
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    rectangle_{width, height, pos}
  {
    if (rectangle_.width <= 0.0 || rectangle_.height <= 0.0)
    {
      throw std::invalid_argument("Rectangle: width and height must be greater than 0");
    }
  }

  double Rectangle::getArea() const
  {
    return rectangle_.width * rectangle_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_;
  }

  void Rectangle::move(const point_t& new_pos)
  {
    rectangle_.pos = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    rectangle_.pos.x += dx;
    rectangle_.pos.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Rectangle: factor must be greater than zero");
    }
    rectangle_.width *= factor;
    rectangle_.height *= factor;
  }
  Rectangle* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}

