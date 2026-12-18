#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "rectangle.hpp"

namespace merkulov {
  class Square: public Shape {
  public:
    Square(double side, const point_t & center);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    Rectangle rectangle_;
  };
}

#endif
