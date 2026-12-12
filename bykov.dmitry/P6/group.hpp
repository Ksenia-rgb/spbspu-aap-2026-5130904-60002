#ifndef GROUP_HPP
#define GROUP_HPP
#include "composite.hpp"
#include <shape.hpp>
#include <base-types.hpp>

namespace bykov
{
  class Group: public Shape, public Composite
  {
  public:
    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t position) override;
    void move(double dx, double dy) override;

  protected:
    void scaleUnsafely(double factor) override;
  };
}

#endif
