#include "xquare.hpp"

#include <cmath>
#include <stdexcept>

namespace bikina
{
  constexpr double two = 2.0;

  Xquare::Xquare(double diagonal, const point_t& pos):
    diagonal_(diagonal),
    center_(pos)
  {
    if (!std::isfinite(diagonal_) || diagonal_ <= 0.0)
    {
      throw std::invalid_argument("Incorrect input. Diagonal must be positive");
    }
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Incorrect position");
    }
  }

  double Xquare::getArea() const
  {
    return diagonal_ * diagonal_ / two;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    return {diagonal_, diagonal_, center_};
  }

  void Xquare::move(const point_t& new_pos)
  {
    if (!std::isfinite(new_pos.x) || !std::isfinite(new_pos.y))
    {
      throw std::invalid_argument("Incorrect position");
    }
    center_ = new_pos;
  }

  void Xquare::move(double x, double y)
  {
    if (!std::isfinite(x) || !std::isfinite(y))
    {
      throw std::invalid_argument("Incorrect displacement");
    }
    center_.x += x;
    center_.y += y;
  }

  void Xquare::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Incorrect input. Factor must be positive");
    }
    diagonal_ *= factor;
  }
}
