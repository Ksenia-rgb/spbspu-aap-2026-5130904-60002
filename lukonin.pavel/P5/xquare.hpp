#ifndef XQUARE_HPP
#define XQUARE_HPP

#include <iostream>
#include "shape.hpp"

namespace lukonin
{
  class Xquare : public Shape
  {
  public:
    Xquare(double diag, point_t pos)
    {
      if (diag <= 0)
      {
      throw std::invalid_argument("Wrong size");
      }
    diag_ = diag;
    pos_ = pos;
    }
    ~Xquare() override = default;
    double getArea() const override
    {
      return 1.0 / 2.0 * diag_ * diag_;
    }
    void move(const point_t& newPos) override
    {
      pos_ = newPos;
    }
    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }
    void scale(const double factor) override
    {
    if (factor <= 0)
      {
      throw std::invalid_argument("Wrong factor");
    }
    diag_ *= factor;
    }
    rectangle_t getFrameRect() const override
    {
      return rectangle_t{diag_, diag_, pos_};
    }

  private:
    double diag_;
    point_t pos_;
  };
}

#endif