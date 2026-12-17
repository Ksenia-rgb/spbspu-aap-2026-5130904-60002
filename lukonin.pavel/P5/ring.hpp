#ifndef RING_HPP
#define RING_HPP

#include <iostream>
#include <stdexcept>
#include "shape.hpp"

namespace lukonin
{
  const double pi = 3.1415;

  class Ring: public Shape
  {
  public:
    Ring(double radius1, double radius2, point_t pos)
    {
      if (radius1 <= 0 || radius2 <= 0 || radius1 >= radius2)
      {
        throw std::invalid_argument("Wrong size");
      }
      radius1_ = radius1;
      radius2_ = radius2;
      pos_ = pos;
    }
    ~Ring() override = default;
    double getArea() const override
    {
      return pi * radius2_ * radius2_ - pi * radius1_ * radius1_;
    }
    void move(const point_t& new_pos) override
    {
      pos_ = new_pos;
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
      radius1_ *= factor;
      radius2_ *= factor;
    }
    rectangle_t getFrameRect() const override
    {
      return rectangle_t{radius2_ * 2, radius2_ * 2, pos_};
    }

  private:
    double radius1_;
    double radius2_;
    point_t pos_;
  };
}

#endif
