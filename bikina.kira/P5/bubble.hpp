#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace bikina
{
  class Bubble: public Shape
  {
  public:
    Bubble(double radius, const point_t &circle_pos, const point_t &figure_pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &new_pos) override;
    void move(double x, double y) override;
    void scale(double factor) override;

  private:
    double radius_;
    point_t circle_pos_;
    point_t figure_pos_;
  };
}

#endif
