#include "diamond.hpp"
#include <stdexcept>

namespace belogolov
{
  Diamond::Diamond(const point_t & pos, double horDiag, double verDiag):
    pos_(pos),
    horDiag_(horDiag),
    verDiag_(verDiag)
  {
    if (horDiag_ <= 0 || verDiag_ <= 0)
    {
      throw std::invalid_argument("ERROR: diagonals must be > 0");
    }
  }

  double Diamond::getArea() const
  {
    return (horDiag_ * verDiag_) / 2.0;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return rectangle_t{horDiag_, verDiag_, pos_};
  }

  void Diamond::move(const point_t & newPos)
  {
    pos_ = newPos;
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
    horDiag_ *= factor;
    verDiag_ *= factor;
  }
}
