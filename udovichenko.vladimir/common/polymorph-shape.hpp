#ifndef POLYMORPH_SHAPE_HPP
#define POLYMORPH_SHAPE_HPP
#include "composite-shape.hpp"
#include "shape.hpp"

namespace udovichenko
{
  class PolymorphShape: public IShape, public CompositeShape
  {
  public:
    PolymorphShape() = default;
    PolymorphShape(std::size_t capacity);
    PolymorphShape(IShape *shape);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    IShape *clone() const override;
  protected:
    void scaleUnsafely(double factor) noexcept override;
  };
}

#endif
