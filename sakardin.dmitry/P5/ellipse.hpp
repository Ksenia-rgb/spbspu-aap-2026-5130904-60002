#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include <cmath>
#include <stdexcept>

#include "shape.hpp"

namespace geometry
{
  constexpr double pi = 3.14159265358979323846;

  class Ellipse : public Shape
  {
  public:
    Ellipse(double rx, double ry);
    Ellipse(double rx, double ry, const point_t& center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& newPos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double rx_;
    double ry_;
    point_t center_;
  };

  inline Ellipse::Ellipse(double rx, double ry)
    : rx_(rx),
      ry_(ry),
      center_{ 0.0, 0.0 }
  {
    if (!std::isfinite(rx_) || !std::isfinite(ry_) ||
      rx_ <= 0.0 || ry_ <= 0.0)
    {
      throw std::invalid_argument("Ellipse: radii must be positive");
    }
  }

  inline Ellipse::Ellipse(double rx, double ry, const point_t& center)
    : rx_(rx),
      ry_(ry),
      center_(center)
  {
    if (!std::isfinite(rx_) || !std::isfinite(ry_) ||
      rx_ <= 0.0 || ry_ <= 0.0 ||
      !std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Ellipse: invalid parameters");
    }
  }

  inline double Ellipse::getArea() const
  {
    return pi * rx_ * ry_;
  }

  inline rectangle_t Ellipse::getFrameRect() const
  {
    return { 2.0 * rx_, 2.0 * ry_, center_ };
  }

  inline void Ellipse::move(const point_t& newPos)
  {
    center_ = newPos;
  }

  inline void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  inline void Ellipse::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Ellipse: scale factor must be positive");
    }

    const double newRx = rx_ * factor;
    const double newRy = ry_ * factor;

    if (!std::isfinite(newRx) || !std::isfinite(newRy))
    {
      throw std::overflow_error("Ellipse: radii overflow");
    }

    rx_ = newRx;
    ry_ = newRy;
  }
}

#endif
