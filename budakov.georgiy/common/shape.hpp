#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace budakov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;

    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& target) noexcept = 0;
    virtual void move(double mv_x, double mv_y) noexcept = 0;
    virtual void scale(double factor) = 0;
    virtual Shape* clone() const = 0;
  };
}

#endif
