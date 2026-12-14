#include "ellipse.hpp"

#include <stdexcept>

namespace yushina
{
  namespace
  {

    constexpr double pi = 3.14159265358979323846;
    constexpr double kDiameterFactor = 2.0;

  }

  Ellipse::Ellipse(const point_t &pos, double rad_x, double rad_y):
    pos_(pos),
    rad_x_(rad_x),
    rad_y_(rad_y)
  {
    if (rad_x <= 0.0 || rad_y <= 0.0)
    {
      throw std::invalid_argument("Error");
    }
  }

  double Ellipse::getArea() const
  {
    return pi * rad_x_ * rad_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {rad_x_ * kDiameterFactor, rad_y_ * kDiameterFactor, pos_};
  }

  void Ellipse::move(const point_t &new_pos)
  {
    pos_ = new_pos;
  }

  void Ellipse::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ellipse::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Error");
    }
    rad_x_ *= k;
    rad_y_ *= k;
  }
  Shape *Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
