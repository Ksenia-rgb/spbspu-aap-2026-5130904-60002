#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

namespace bikina
{
  constexpr double two = 2.0;

  Rectangle::Rectangle(double w, double h, const point_t& pos):
    width_(w),
    height_(h),
    center_(pos)
  {
    if (!std::isfinite(w) || !std::isfinite(h) || w <= 0.0 || h <= 0.0)
    {
      throw std::invalid_argument("Incorrect input. Width and height must be positive");
    }
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Incorrect position");
    }
  }

  Rectangle::Rectangle(const point_t& p1, const point_t& p2):
    width_(std::abs(p2.x - p1.x)),
    height_(std::abs(p2.y - p1.y)),
    center_({ (p1.x + p2.x) / two, (p1.y + p2.y) / two })
  {
    if (!std::isfinite(p1.x) || !std::isfinite(p1.y) ||
        !std::isfinite(p2.x) || !std::isfinite(p2.y) ||
        (p1.x == p2.x) || (p1.y == p2.y))
    {
      throw std::invalid_argument("Incorrect input. Two points must form a rectangle");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t& new_pos)
  {
    if (!std::isfinite(new_pos.x) || !std::isfinite(new_pos.y))
    {
      throw std::invalid_argument("Incorrect position");
    }
    center_ = new_pos;
  }

  void Rectangle::move(double x, double y)
  {
    if (!std::isfinite(x) || !std::isfinite(y))
    {
      throw std::invalid_argument("Incorrect displacement");
    }
    center_.x += x;
    center_.y += y;
  }

  void Rectangle::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Incorrect input. Factor must be positive");
    }
    width_ *= factor;
    height_ *= factor;
  }
}
