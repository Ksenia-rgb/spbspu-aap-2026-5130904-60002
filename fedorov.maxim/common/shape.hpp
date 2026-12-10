#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace fedorov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;

    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(point_t new_pos) = 0;
    virtual void move(double delta_x, double delta_y) = 0;
    void scale(double factor);

    virtual Shape* clone() const = 0;
  protected:
    virtual void scaleUnsafely(double factor) = 0;
  };
}

#endif
