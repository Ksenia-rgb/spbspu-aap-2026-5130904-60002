#include "xquare.hpp"
#include <cmath>
#include <stdexcept>

namespace
{
  constexpr double sqrt2 = 1.4142135623730951;
  constexpr double two = 2.0;
}

namespace gorkova
{
  Xquare::Xquare(double side, const point_t& pos):
    side_(side),
    pos_(pos)
  {
    if (side_ <= 0.0)
    {
      throw std::invalid_argument("Xquare: side must be > 0");
    }
  }
  double Xquare::getArea() const
  {
    return side_ * side_;
  }
  rectangle_t Xquare::getFrameRect() const
  {
    const double diag = side_ * sqrt2;
    return {diag, diag, pos_};
  }
  void Xquare::move(const point_t& new_pos)
  {
    pos_ = new_pos;
  }

  void Xquare::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Xquare::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Xquare: factor must be greater than zero");
    }
    side_ *= factor;
  }
  Xquare* Xquare::clone() const
  {
    return new Xquare(*this);
  }
}
