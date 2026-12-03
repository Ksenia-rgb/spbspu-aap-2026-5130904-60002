#include "complexquad.hpp"

namespace budakov
{
  const double eps = 1e-9;
  const double half = 0.5;
  const double four = 4;

  Complexquad::Complexquad(const point_t& p1, const point_t& p2, const point_t& p3, const point_t& p4):
    p_{p1, p2, p3, p4},
    center_{0.0, 0.0},
    crossed_type_(false)
  {
    bool cross1 = false;
    point_t pot_center1{};
    const double det1 = (p_[1].x - p_[0].x) * (p_[3].y - p_[2].y) - (p_[1].y - p_[0].y) * (p_[3].x - p_[2].x);
    if (std::abs(det1) >= eps)
    {
      const double t1 = ((p_[2].x - p_[0].x) * (p_[3].y - p_[2].y) - (p_[2].y - p_[0].y) * (p_[3].x - p_[2].x)) / det1;
      const double u1 = ((p_[2].x - p_[0].x) * (p_[1].y - p_[0].y) - (p_[2].y - p_[0].y) * (p_[1].x - p_[0].x)) / det1;
      if (t1 < 1 - eps && t1 > eps && u1 < 1 - eps && u1 > eps)
      {
        cross1 = true;
        pot_center1.x = p_[0].x + t1 * (p_[1].x - p_[0].x);
        pot_center1.y = p_[0].y + t1 * (p_[1].y - p_[0].y);
      }
    }

    bool cross2 = false;
    point_t pot_center2{};
    const double det2 = (p_[2].x - p_[1].x) * (p_[0].y - p_[3].y) - (p_[2].y - p_[1].y) * (p_[0].x - p_[3].x);
    if (std::abs(det2) >= eps)
    {
      const double t2 = ((p_[3].x - p_[1].x) * (p_[0].y - p_[3].y) - (p_[3].y - p_[1].y) * (p_[0].x - p_[3].x)) / det2;
      const double u2 = ((p_[3].x - p_[1].x) * (p_[2].y - p_[1].y) - (p_[3].y - p_[1].y) * (p_[2].x - p_[1].x)) / det2;
      if (t2 < 1 - eps && t2 > eps && u2 < 1 - eps && u2 > eps)
      {
        cross2 = true;
        pot_center2.x = p_[1].x + t2 * (p_[2].x - p_[1].x);
        pot_center2.y = p_[1].y + t2 * (p_[2].y - p_[1].y);
      }
    }

    if (cross1 == cross2)
    {
      throw std::invalid_argument("The shape is not a Complexquad\n");
    }

    if (cross1)
    {
      center_ = pot_center1;
    }
    else
    {
      center_ = pot_center2;
    }

    double area1 = 0.0;
    double area2 = 0.0;
    if (cross1)
    {
      const double term1 = (center_.x - p_[0].x) * (p_[3].y - p_[0].y);
      const double term2 = (p_[3].x - p_[0].x) * (center_.y - p_[0].y);
      area1 = half * std::abs(term1 - term2);

      const double term3 = (p_[2].x - p_[1].x) * (center_.y - p_[1].y);
      const double term4 = (center_.x - p_[1].x) * (p_[2].y - p_[1].y);
      area2 = half * std::abs(term3 - term4);
    }
    else
    {
      const double term1 = (p_[1].x - p_[0].x) * (center_.y - p_[0].y);
      const double term2 = (center_.x - p_[0].x) * (p_[1].y - p_[0].y);
      area1 = half * std::abs(term1 - term2);

      const double term3 = (p_[3].x - p_[2].x) * (center_.y - p_[2].y);
      const double term4 = (center_.x - p_[2].x) * (p_[3].y - p_[2].y);
      area2 = half * std::abs(term3 - term4);
    }

    if (area1 < eps || area2 < eps)
    {
      throw std::invalid_argument("Degenerate complexquad");
    }

    crossed_type_ = cross1;
  }

  double Complexquad::getArea() const
  {
    if (crossed_type_)
    {
      const double term1 = (center_.x - p_[0].x) * (p_[3].y - p_[0].y);
      const double term2 = (p_[3].x - p_[0].x) * (center_.y - p_[0].y);
      const double area1 = half * std::abs(term1 - term2);

      const double term3 = (p_[2].x - p_[1].x) * (center_.y - p_[1].y);
      const double term4 = (center_.x - p_[1].x) * (p_[2].y - p_[1].y);
      const double area2 = half * std::abs(term3 - term4);

      return area1 + area2;
    }
    const double term1 = (p_[1].x - p_[0].x) * (center_.y - p_[0].y);
    const double term2 = (center_.x - p_[0].x) * (p_[1].y - p_[0].y);
    const double area1 = half * std::abs(term1 - term2);

    const double term3 = (p_[3].x - p_[2].x) * (center_.y - p_[2].y);
    const double term4 = (center_.x - p_[2].x) * (p_[3].y - p_[2].y);
    const double area2 = half * std::abs(term3 - term4);

    return area1 + area2;
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    double min_x = p_[0].x;
    double min_y = p_[0].y;
    double max_x = p_[0].x;
    double max_y = p_[0].y;

    for (int i = 0; i < 4; i++)
    {
      if (p_[i].x < min_x)
      {
        min_x = p_[i].x;
      }
      if (p_[i].x > max_x)
      {
        max_x = p_[i].x;
      }
      if (p_[i].y < min_y)
      {
        min_y = p_[i].y;
      }
      if (p_[i].y > max_y)
      {
        max_y = p_[i].y;
      }
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    return {width, height, {min_x + width / 2, min_y + height / 2}};
  }

  void Complexquad::move(const point_t& target) noexcept
  {
    const double dx = target.x - center_.x;
    const double dy = target.y - center_.y;

    center_ = target;
    for (int i = 0; i < 4; i++)
    {
      p_[i].x += dx;
      p_[i].y += dy;
    }
  }

  void Complexquad::move(double mv_x, double mv_y) noexcept
  {
    center_.x += mv_x;
    center_.y += mv_y;
    for (int i = 0; i < 4; i++)
    {
      p_[i].x += mv_x;
      p_[i].y += mv_y;
    }
  }

  void Complexquad::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Wrong factor\n");
    }
    for (int i = 0; i < 4; i++)
    {
      p_[i].x = center_.x + (p_[i].x - center_.x) * factor;
      p_[i].y = center_.y + (p_[i].y - center_.y) * factor;
    }
  }

  Shape* Complexquad::clone() const
  {
    return new Complexquad(*this);
  }
}
