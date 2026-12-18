#include "diamond.hpp"
#include <stdexcept>

namespace udovichenko
{
  Diamond::Diamond(double diagonal_x, double diagonal_y, const point_t &center):
    diagonal_x_(diagonal_x),
    diagonal_y_(diagonal_y),
    center_(center)
  {
    if (diagonal_x <= 0 || diagonal_y <= 0)
    {
      throw std::invalid_argument("Diamond diagonals must be positive numbers");
    }
  }

  Diamond::Diamond(const point_t &left, const point_t &center, const point_t &top):
    diagonal_x_(2 * (center.x - left.x)),
    diagonal_y_(2 * (top.y - center.y)),
    center_(center)
  {
    if (top.x != center.x || left.y != center.y || left.x >= center.x || top.y <= center.y)
    {
      throw std::invalid_argument("Invalid vertixes for diamond");
    }
  }

  double Diamond::getArea() const noexcept
  {
    return diagonal_x_ * diagonal_y_ / 2;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {diagonal_x_, diagonal_y_, center_};
  }

  void Diamond::move(const point_t &p)
  {
    center_ = p;
  }

  void Diamond::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  IShape *Diamond::clone() const
  {
    return new Diamond(*this);
  }

  void Diamond::scaleUnsafely(double factor) noexcept
  {
    diagonal_x_ *= factor;
    diagonal_y_ *= factor;
  }
}
