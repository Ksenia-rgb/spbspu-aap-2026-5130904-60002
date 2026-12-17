#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <stdexcept>
#include "shape.hpp"

class Rectangle: public Shape {
public:
  Rectangle(const rectangle_t& rect):
    rect_(rect)
  {
    if (rect_.width <= 0.0 || rect_.height <= 0.0) {
      throw std::invalid_argument("Rectangle: sides must be positive");
    }
  }

  Rectangle(double width, double height, point_t pos):
    Rectangle(rectangle_t{width, height, pos})
  {}

  double getArea() const override
  {
    return rect_.width * rect_.height;
  }

  rectangle_t getFrameRect() const override
  {
    return rect_;
  }

  void move(point_t p) override
  {
    rect_.pos = p;
  }

  void move(double dx, double dy) override
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void scale(double k) override
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Rectangle: scale factor must be positive");
    }
    rect_.width *= k;
    rect_.height *= k;
  }

private:
  rectangle_t rect_;
};

#endif
