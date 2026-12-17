#ifndef XQUARE_HPP
#define XQUARE_HPP

#include <iostream>
#include <stdexcept>
#include "shape.hpp"

namespace lukonin
{
  class Xquare: public Shape
  {
  public:
    Xquare(double diag, point_t pos);
    ~Xquare() override = default;
    double getArea() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    rectangle_t getFrameRect() const override;
    Xquare* clone() const override;

  private:
    double diag_;
    point_t pos_;
  };
}

#endif
