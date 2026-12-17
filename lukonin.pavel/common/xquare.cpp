#include "xquare.hpp"

namespace lukonin
{
    Xquare::Xquare(double diag, point_t pos)
    {
      if (diag <= 0)
      {
        throw std::invalid_argument("Wrong size");
      }
      diag_ = diag;
      pos_ = pos;
    }

    double Xquare::getArea() const
    {
      const double half = 0.5;
      return half * diag_ * diag_;
    }

    void Xquare::move(const point_t& new_pos)
    {
      pos_ = new_pos;
    }

    void Xquare::move(double dx, double dy)
    {
      pos_.x += dx;
      pos_.y += dy;
    }

    void Xquare::scale(double factor)
    {
      if (factor <= 0)
      {
        throw std::invalid_argument("Wrong factor");
      }
      diag_ *= factor;
    }

    rectangle_t Xquare::getFrameRect() const
    {
      return rectangle_t{diag_, diag_, pos_};
    }

    Xquare* Xquare::clone() const
    {
        return new Xquare(*this);
    }
}
