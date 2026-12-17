#include "rubber.hpp"
#include <cmath>
#include <stdexcept>

namespace
{
  constexpr double pi = 3.14159265358979323846;
  constexpr double two = 2.0;
}

namespace gorkova
{
  Rubber::Rubber(double inner_r, double outer_r, const point_t& inner_c, const point_t& outer_c):
    inner_r_(inner_r),
    outer_r_(outer_r),
    inner_c_(inner_c),
    outer_c_(outer_c)
  {
    if (!(inner_r_ > 0.0))
    {
      throw std::invalid_argument("Rubber: inner radius must be > 0");
    }
    if (!(outer_r_ > inner_r_))
    {
      throw std::invalid_argument("Rubber: outer radius must be > inner radius");
    }

    const double distance = std::hypot(outer_c_.x - inner_c_.x, outer_c_.y - inner_c_.y);
    if (distance == 0.0)
    {
      throw std::invalid_argument("Rubber: centers must differ");
    }
    if (distance + inner_r_ >= outer_r_)
    {
      throw std::invalid_argument("Rubber: inner circle must be strictly inside outer");
    }
  }

  double Rubber::getArea() const
  {
    return pi * (outer_r_ * outer_r_ - inner_r_ * inner_r_);
  }

  rectangle_t Rubber::getFrameRect() const
  {
    return {two * outer_r_, two * outer_r_, outer_c_};
  }

  void Rubber::move(const point_t& new_pos)
  {
    move(new_pos.x - inner_c_.x, new_pos.y - inner_c_.y);
  }

  void Rubber::move(double dx, double dy)
  {
    inner_c_.x += dx;
    inner_c_.y += dy;
    outer_c_.x += dx;
    outer_c_.y += dy;
  }

  void Rubber::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Rubber: factor must be > 0");
    }
    inner_r_ *= factor;
    outer_r_ *= factor;
    outer_c_.x = inner_c_.x + (outer_c_.x - inner_c_.x) * factor;
    outer_c_.y = inner_c_.y + (outer_c_.y - inner_c_.y) * factor;
  }
  Rubber* Rubber::clone() const
  {
    return new Rubber(*this);
  }
}
