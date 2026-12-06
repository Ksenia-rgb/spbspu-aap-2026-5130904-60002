#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace gorkova
{
  class Xquare: public Shape
  {
  public:
    Xquare(double side, const point_t& pos);
    virtual ~Xquare() = default;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Xquare* clone() const override;
  private:
    double side_;
    point_t pos_;
  };
}

#endif
