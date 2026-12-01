#include "ellipse.hpp"
#include <stdexcept>

namespace ershova
{
    const double PI = 3.14;

    Ellipse::Ellipse(point_t center, double radiusX, double radiusY) :
        center_(center),
        radiusX_(radiusX),
        radiusY_(radiusY)
    {
      if (radiusX_ <= 0.0 || radiusY_ <= 0.0)
      {
        throw std::invalid_argument("Ellipse radius must be > 0");
      }
    }
    double Ellipse::getArea() const
    {
        return PI * radiusX_ * radiusY_;
    }

    rectangle_t Ellipse::getFrameRect() const
    {
        return { 2.0 * radiusX_, 2.0 * radiusY_, center_ };
    }

    void Ellipse::move(point_t point)
    {
        center_ = point;
    }

    void Ellipse::move(double dx, double dy)
    {
        center_.x += dx;
        center_.y += dy;
    }

    void Ellipse::scale(double factor)
    {
        radiusX_ *= factor;
        radiusY_ *= factor;
    }
}
