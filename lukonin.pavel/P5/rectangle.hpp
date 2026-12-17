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
    Rectangle(double width, double height, point_t pos)
    {
      if (width <= 0 || height <= 0)
      {
        throw std::invalid_argument("Wrong size");
      }
      width_ = width;
      height_ = height;
      pos_ = pos;
    }
    ~Rectangle() override = default;
    double getArea() const override
    {
      return height_ * width_;
    }
    void move(const point_t& new_pos) override
    {
      pos_ = new_pos;
    }
    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }
    void scale(const double factor) override
    {
      if (factor <= 0)
      {
        throw std::invalid_argument("Wrong factor");
      }
      width_ *= factor;
      height_ *= factor;
    }
    rectangle_t getFrameRect() const override
    {
      return rectangle_t{width_, height_, pos_};
    }

  private:
    double width_;
    double height_;
    point_t pos_;
  };
}

#endif
