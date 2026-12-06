#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace gorkova
{
  class Rubber: public Shape
  {
  public:
    Rubber(double inner_r, double outer_r, const point_t& inner_c, const point_t& outer_c);
    virtual ~Rubber() = default;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Rubber* clone() const override;
  private:
    double inner_r_;
    double outer_r_;
    point_t inner_c_;
    point_t outer_c_;
  };
}

#endif
