#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace budakov
{
  class Rectangle: public Shape
  {
    double width_;
    double height_;
    point_t center_;

  public:
    Rectangle(double width, double height, const point_t& center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& target) noexcept override;
    void move(double mv_x, double mv_y) noexcept override;
    void scale(double factor) override;
    Shape* clone() const override;
  };
}

#endif
