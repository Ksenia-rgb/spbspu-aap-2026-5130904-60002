#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace belogolov
{
  class Square: public Shape
  {
  public:
    Square(const point_t & pos, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & new_pos) override;
    void move(double dx, double dy) override;
    void scaleUnsafely(double factor) override;
    Shape* clone() const override;
  private:
    rectangle_t rect_;
  };
}

#endif
