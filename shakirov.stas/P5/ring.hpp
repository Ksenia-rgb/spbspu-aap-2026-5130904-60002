#ifndef RING_HPP
#define RING_HPP

#include <stdexcept>
#include "shape.hpp"
class Ring: public Shape {
public:
  Ring(point_t center, double innerRadius, double outerRadius):
    center_(center),
    innerRadius_(innerRadius),
    outerRadius_(outerRadius)
  {
    if (innerRadius_ <= 0.0 || outerRadius_ <= 0.0) {
      throw std::invalid_argument("Ring: radii must be positive");
    }
    if (innerRadius_ >= outerRadius_) {
      throw std::invalid_argument("Ring: inner radius must be less than outer radius");
    }
  }
  double getArea() const override
  {
    return PI * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
  }

  rectangle_t getFrameRect() const override
  {
    return rectangle_t{2 * outerRadius_, 2 * outerRadius_, center_};
  }

  void move(point_t p) override
  {
    center_ = p;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double k) override
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Ring: scale factor must be positive");
    }
    innerRadius_ *= k;
    outerRadius_ *= k;
  }
private:
  point_t center_;
  double innerRadius_;
  double outerRadius_;
};

#endif
