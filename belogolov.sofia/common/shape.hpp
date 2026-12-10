#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"
#include <stdexcept>

namespace belogolov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t & new_pos) = 0;
    virtual void move(double dx, double dy) = 0;
    void scale(double factor)
    {
      if (factor <= 0)
      {
        throw std::invalid_argument("ERROR: scale factor must be > 0");
      }
      scaleUnsafely(factor);
    }
    virtual void scaleUnsafely(double factor) = 0;
    virtual Shape* clone() const = 0;
  };
}

#endif
