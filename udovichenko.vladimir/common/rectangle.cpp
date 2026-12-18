#include "rectangle.hpp"
#include <stdexcept>

namespace udovichenko
{
  Rectangle::Rectangle(double width, double height, const point_t &center):
    width_(width),
    height_(height),
    center_(center)
  {
    if (width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle width or height");
    }
  }

  Rectangle::Rectangle(const point_t &bottom_left, const point_t &top_right)
  {
    if (bottom_left.x >= top_right.x || bottom_left.y >= top_right.y)
    {
      throw std::invalid_argument("Bottom left point must be strictly below and to the left of top right");
    }

    width_ = top_right.x - bottom_left.x;
    height_ = top_right.y - bottom_left.y;
    center_ = {(bottom_left.x + top_right.x) / 2, (bottom_left.y + top_right.y) / 2};
  }

  double Rectangle::getArea() const noexcept
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t &p)
  {
    center_ = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  IShape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  void Rectangle::scaleUnsafely(double factor) noexcept
  {
    width_ *= factor;
    height_ *= factor;
  }
}
