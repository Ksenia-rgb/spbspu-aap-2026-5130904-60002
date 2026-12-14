#include <triangle.hpp>

#include <stdexcept>

namespace
{
  constexpr double kCentroidDivisor = 3.0;
  constexpr double kHalfAreaFactor = 0.5;
  constexpr double kCenterDivisor = 2.0;
}

namespace yushina
{
  Triangle::Triangle(const point_t &p1, const point_t &p2, const point_t &p3):
    pos_{},
    p1_(p1),
    p2_(p2),
    p3_(p3)
  {
    updateCentroid();
  }

  void Triangle::updateCentroid()
  {
    pos_.x = (p1_.x + p2_.x + p3_.x) / kCentroidDivisor;
    pos_.y = (p1_.y + p2_.y + p3_.y) / kCentroidDivisor;
  }

  double Triangle::getArea() const
  {
    const double cross = (p2_.x - p1_.x) * (p3_.y - p1_.y) - (p3_.x - p1_.x) * (p2_.y - p1_.y);
    return kHalfAreaFactor * (cross < 0.0 ? -cross : cross);
  }

  rectangle_t Triangle::getFrameRect() const
  {
    double min_x = p1_.x;
    double max_x = p1_.x;
    double min_y = p1_.y;
    double max_y = p1_.y;

    if (p2_.x < min_x)
    {
      min_x = p2_.x;
    }
    if (p2_.x > max_x)
    {
      max_x = p2_.x;
    }
    if (p2_.y < min_y)
    {
      min_y = p2_.y;
    }
    if (p2_.y > max_y)
    {
      max_y = p2_.y;
    }

    if (p3_.x < min_x)
    {
      min_x = p3_.x;
    }
    if (p3_.x > max_x)
    {
      max_x = p3_.x;
    }
    if (p3_.y < min_y)
    {
      min_y = p3_.y;
    }
    if (p3_.y > max_y)
    {
      max_y = p3_.y;
    }

    rectangle_t rect;
    rect.width = max_x - min_x;
    rect.height = max_y - min_y;
    rect.pos.x = (min_x + max_x) / kCenterDivisor;
    rect.pos.y = (min_y + max_y) / kCenterDivisor;

    return rect;
  }

  void Triangle::move(const point_t &new_pos)
  {
    const double dx = new_pos.x - pos_.x;
    const double dy = new_pos.y - pos_.y;
    move(dx, dy);
  }

  void Triangle::move(double dx, double dy)
  {
    p1_.x += dx;
    p1_.y += dy;
    p2_.x += dx;
    p2_.y += dy;
    p3_.x += dx;
    p3_.y += dy;
    updateCentroid();
  }

  void Triangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Error");
    }
    p1_.x = pos_.x + (p1_.x - pos_.x) * k;
    p1_.y = pos_.y + (p1_.y - pos_.y) * k;
    p2_.x = pos_.x + (p2_.x - pos_.x) * k;
    p2_.y = pos_.y + (p2_.y - pos_.y) * k;
    p3_.x = pos_.x + (p3_.x - pos_.x) * k;
    p3_.y = pos_.y + (p3_.y - pos_.y) * k;
  }
  Shape *Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
