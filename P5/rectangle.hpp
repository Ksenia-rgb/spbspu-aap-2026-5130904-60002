#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <cmath>
#include <stdexcept>

#include "shape.hpp"

namespace geometry
{
  class Rectangle : public Shape
  {
  public:
    Rectangle(double width, double height);
    Rectangle(double width, double height, const point_t& center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& newPos) override;
    void move(double moveX, double moveY) override;
    void scale(double factor) override;

  private:
    double width_;
    double height_;
    point_t center_;
  };

  inline Rectangle::Rectangle(double width, double height)
    : width_(width),
      height_(height),
      center_{ 0.0, 0.0 }
  {
    if (!std::isfinite(width_) || !std::isfinite(height_) ||
      width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Rectangle: width and height must be positive");
    }
  }

  inline Rectangle::Rectangle(double width, double height, const point_t& center)
    : width_(width),
      height_(height),
      center_(center)
  {
    if (!std::isfinite(width_) || !std::isfinite(height_) ||
      width_ <= 0.0 || height_ <= 0.0 ||
      !std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Rectangle: invalid parameters");
    }
  }

  inline double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  inline rectangle_t Rectangle::getFrameRect() const
  {
    return { width_, height_, center_ };
  }

  inline void Rectangle::move(const point_t& newPos)
  {
    center_ = newPos;
  }

  inline void Rectangle::move(double moveX, double moveY)
  {
    center_.x += moveX;
    center_.y += moveY;
  }

  inline void Rectangle::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Rectangle: scale factor must be positive");
    }

    const double newWidth = width_ * factor;
    const double newHeight = height_ * factor;

    if (!std::isfinite(newWidth) || !std::isfinite(newHeight))
    {
      throw std::overflow_error("Rectangle: dimensions overflow");
    }

    width_ = newWidth;
    height_ = newHeight;
  }
}

#endif
