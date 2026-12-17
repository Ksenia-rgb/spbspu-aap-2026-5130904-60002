#include "rectangle.hpp"

namespace lukonin
{
    Rectangle::Rectangle(double width, double height, point_t pos)
    {
        if (width <= 0 || height <= 0)
        {
            throw std::invalid_argument("Wrong size");
        }
        width_ = width;
        height_ = height;
        pos_ = pos;
    }

    double Rectangle::getArea() const
    {
      return height_ * width_;
    }

    void Rectangle::move(const point_t& new_pos)
    {
      pos_ = new_pos;
    }

    void Rectangle::move(double dx, double dy)
    {
      pos_.x += dx;
      pos_.y += dy;
    }

    void Rectangle::scale(double factor)
    {
      if (factor <= 0)
      {
        throw std::invalid_argument("Wrong factor");
      }
      width_ *= factor;
      height_ *= factor;
    }

    rectangle_t Rectangle::getFrameRect() const
    {
      return rectangle_t{width_, height_, pos_};
    }

    Rectangle* Rectangle::clone() const
    {
        return new Rectangle(*this);
    }
}
