#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace geometry
{
  class Shape
  {
  public:
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& new_pos) = 0;
    virtual void move(double move_x, double move_y) = 0;
    virtual void scale(double factor) = 0;

    virtual ~Shape() = default;
  };
}

#endif
