#include "ellipse.hpp"
#include <stdexcept>

namespace ershova
{
  const double PI = 3.14;

  Ellipse::Ellipse(point_t center, double radius_x, double radius_y):
    center_(center),
    radius_x_(radius_x),
    radius_y_(radius_y)
  {
    if (radius_x_ <= 0.0 || radius_y_ <= 0.0)
    {
      throw std::invalid_argument("Ellipse radius must be > 0");
    }
  }
  double Ellipse::getArea() const
  {
    return PI * radius_y_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2.0 * radius_x_, 2.0 * radius_y_, center_};
  }

  void Ellipse::move(point_t point)
  {
    center_ = point;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    radius_x_ *= factor;
    radius_y_ *= factor;
  }
}
