#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include "shape.hpp"

namespace merkulov {
  class Complexquad: public Shape {
  public:
    Complexquad(const point_t & a, const point_t & b, const point_t & c, const point_t & d);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t vertices_[4];
    point_t center_;
  };
}

#endif
