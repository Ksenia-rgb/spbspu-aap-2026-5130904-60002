#include "rectangle.hpp"
#include <stdexcept>
namespace ershova
{
    Rectangle::Rectangle(point_t center, double width, double height) :
        center_(center),
        width_(width),
        height_(height)
    {
        if (width <= 0 || height <= 0) {
            throw std::invalid_argument("Rectangle sides must be > 0");
        }
    }
    double Rectangle::getArea() const
    {
        return width_ * height_;
    }
    rectangle_t Rectangle::getFrameRect() const
    {
        return rectangle_t{ width_, height_, center_ };
    }
    void Rectangle::move(point_t pos)
    {
        center_ = pos;
    }
    void Rectangle::move(double dx, double dy)
    {
        center_.x += dx;
        center_.y += dy;
    }
    void Rectangle::scale(double factor)
    {
        width_ *= factor;
        height_ *= factor;
    }
}
