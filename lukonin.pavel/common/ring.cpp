#include "ring.hpp"

namespace lukonin
{
    Ring::Ring(double radius1, double radius2, point_t pos)
    {
      if (radius1 <= 0 || radius2 <= 0 || radius1 >= radius2)
      {
        throw std::invalid_argument("Wrong size");
      }
      radius1_ = radius1;
      radius2_ = radius2;
      pos_ = pos;
    }

    double Ring::getArea() const
    {
      return pi * radius2_ * radius2_ - pi * radius1_ * radius1_;
    }

    void Ring::move(const point_t& new_pos)
    {
      pos_ = new_pos;
    }

    void Ring::move(double dx, double dy)
    {
      pos_.x += dx;
      pos_.y += dy;
    }

    void Ring::scale(double factor)
    {
      if (factor <= 0)
      {
        throw std::invalid_argument("Wrong factor");
      }
      radius1_ *= factor;
      radius2_ *= factor;
    }

    rectangle_t Ring::getFrameRect() const
    {
      return rectangle_t{radius2_ * 2, radius2_ * 2, pos_};
    }

    Ring* Ring::clone() const
    {
        return new Ring(*this);
    }
}
