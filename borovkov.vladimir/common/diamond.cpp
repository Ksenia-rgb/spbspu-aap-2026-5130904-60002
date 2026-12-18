#include "diamond.hpp"

#include <stdexcept>
#include <algorithm>

namespace borovkov
{
  const double half_to_full = 2.0;
  Diamond::Diamond(double fg, double sd, const point_t& pos):
    first_diag_(fg),
    second_diag_(sd),
    center_(pos)
  {
    if (fg <= 0 || sd <= 0)
    {
      throw std::invalid_argument("Incorrect input. Both diagonals must be positive");
    }
  }

  Diamond::Diamond(double x1, double y1, double x2, double y2, double x3, double y3):
    first_diag_(0),
    second_diag_(0),
    center_({0.0, 0.0})
  {
    if (x1 == x2 && y1 == y3)
    {
      center_ = {x1, y1};
      first_diag_ = half_to_full * std::abs(x3 - x1);
      second_diag_ = half_to_full * std::abs(y2 - y1);
    }
    else if (x1 == x3 && y1 == y2)
    {
      center_ = {x1, y1};
      first_diag_ = half_to_full * std::abs(x2 - x1);
      second_diag_ = half_to_full * std::abs(y3 - y1);
    }
    else if (x2 == x1 && y2 == y3)
    {
      center_ = {x2, y2};
      first_diag_ = half_to_full * std::abs(x3 - x2);
      second_diag_ = half_to_full * std::abs(y1 - y2);
    }
    else if (x2 == x3 && y2 == y1)
    {
      center_ = {x2, y2};
      first_diag_ = half_to_full * std::abs(x1 - x2);
      second_diag_ = half_to_full * std::abs(y3 - y2);
    }
    else if (x3 == x1 && y3 == y2)
    {
      center_ = {x3, y3};
      first_diag_ = half_to_full * std::abs(x2 - x3);
      second_diag_ = half_to_full * std::abs(y1 - y3);
    }
    else if (x3 == x2 && y3 == y1)
    {
      center_ = {x3, y3};
      first_diag_ = half_to_full * std::abs(x1 - x3);
      second_diag_ = half_to_full * std::abs(y2 - y3);
    }
    else
    {
      throw std::invalid_argument("Invalid diamond vertices");
    }

    if (first_diag_ <= 0.0 || second_diag_ <= 0.0)
    {
      throw std::invalid_argument("Diamond diagonals must be positive");
    }
  }

  double Diamond::getArea() const
  {
    return first_diag_ * second_diag_ / 2;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {first_diag_, second_diag_, center_};
  }

  void Diamond::move(const point_t& new_pos)
  {
    center_ = new_pos;
  }

  void Diamond::move(double x, double y)
  {
    center_.x += x;
    center_.y += y;
  }

  void Diamond::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Incorrect input. Factor must be positive");
    }
    first_diag_ *= factor;
    second_diag_ *= factor;
  }

  Shape* Diamond::clone() const
  {
    return new Diamond(*this);
  }
}
