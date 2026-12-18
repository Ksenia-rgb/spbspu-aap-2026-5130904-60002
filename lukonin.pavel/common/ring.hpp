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
    Ring(double radius1, double radius2, point_t pos);
    ~Ring() override = default;
    double getArea() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    rectangle_t getFrameRect() const override;
    Ring* clone() const override;

  private:
    double radius1_;
    double radius2_;
    point_t pos_;
  };
}

#endif
