#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include <stdexcept>
#include "shape.hpp"

class Ellipse: public Shape {
public:
  Ellipse(point_t center, double radiusX, double radiusY):
    center_(center),
    radiusX_(radiusX),
    radiusY_(radiusY)
  {
    if (radiusX_ <= 0.0 || radiusY_ <= 0.0) {
      throw std::invalid_argument("Ellipse: radii must be positive");
    }
  }

  double getArea() const override
  {
    return PI * radiusX_ * radiusY_;
  }

  rectangle_t getFrameRect() const override
  {
    return rectangle_t{2 * radiusX_, 2 * radiusY_, center_};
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
      throw std::invalid_argument("Ellipse: scale factor must be positive");
    }
    radiusX_ *= k;
    radiusY_ *= k;
  }

private:
  point_t center_;
  double radiusX_;
  double radiusY_;
};

#endif
