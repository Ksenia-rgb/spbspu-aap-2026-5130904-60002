#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace bikina
{
  class Xquare: public Shape
  {
  public:
    Xquare(double diagonal, const point_t &pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &new_pos) override;
    void move(double x, double y) override;
    void scale(double factor) override;

  private:
    double diagonal_;
    point_t center_;
  };
}

#endif
