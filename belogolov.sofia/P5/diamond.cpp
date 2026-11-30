#include "diamond.hpp"
#include <stdexcept>

namespace belogolov
{
  const double two = 2.0;
  Diamond::Diamond(const point_t & pos, double hor_diag, double ver_diag):
    pos_(pos),
    hor_diag_(hor_diag),
    ver_diag_(ver_diag)
  {
    if (hor_diag_ <= 0 || ver_diag_ <= 0)
    {
      throw std::invalid_argument("ERROR: diagonals must be > 0");
    }
  }

  double Diamond::getArea() const
  {
    return (hor_diag_ * ver_diag_) / two;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return rectangle_t{hor_diag_, ver_diag_, pos_};
  }

  void Diamond::move(const point_t & new_pos)
  {
    pos_ = new_pos;
  }

  void Diamond::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Diamond::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("ERROR: scale factor must be > 0");
    }
    hor_diag_ *= factor;
    ver_diag_ *= factor;
  }
}
