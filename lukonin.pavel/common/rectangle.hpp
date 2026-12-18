#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <iostream>
#include <stdexcept>
#include "shape.hpp"

namespace lukonin
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, point_t pos);
    ~Rectangle() override = default;
    double getArea() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    rectangle_t getFrameRect() const override;
    Rectangle* clone() const override;

  private:
    double width_;
    double height_;
    point_t pos_;
  };
}

#endif
