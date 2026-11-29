#include "bubble.hpp"

#include <cmath>
#include <stdexcept>

namespace bikina
{
  constexpr double two = 2.0;

  Bubble::Bubble(double radius, const point_t &circle_pos, const point_t &figure_pos):
    radius_(radius),
    circle_pos_(circle_pos),
    figure_pos_(figure_pos)
  {
    if (!std::isfinite(radius_) || radius_ <= 0.0)
    {
      throw std::invalid_argument("Incorrect input. Radius must be positive");
    }
    if (!std::isfinite(circle_pos_.x) || !std::isfinite(circle_pos_.y) || !std::isfinite(figure_pos_.x)
        || !std::isfinite(figure_pos_.y))
    {
      throw std::invalid_argument("Incorrect position");
    }

    const double dx = circle_pos_.x - figure_pos_.x;
    const double dy = circle_pos_.y - figure_pos_.y;
    const double distance = std::hypot(dx, dy);
    if (distance == 0.0 || distance >= radius_)
    {
      throw std::invalid_argument("Figure center must be inside the circle and differ from its center");
    }
  }

  double Bubble::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {two * radius_, two * radius_, circle_pos_};
  }

  void Bubble::move(const point_t &new_pos)
  {
    if (!std::isfinite(new_pos.x) || !std::isfinite(new_pos.y))
    {
      throw std::invalid_argument("Incorrect position");
    }
    const double dx = new_pos.x - figure_pos_.x;
    const double dy = new_pos.y - figure_pos_.y;
    circle_pos_.x += dx;
    circle_pos_.y += dy;
    figure_pos_ = new_pos;
  }

  void Bubble::move(double x, double y)
  {
    if (!std::isfinite(x) || !std::isfinite(y))
    {
      throw std::invalid_argument("Incorrect displacement");
    }
    circle_pos_.x += x;
    circle_pos_.y += y;
    figure_pos_.x += x;
    figure_pos_.y += y;
  }

  void Bubble::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Incorrect input. Factor must be positive");
    }
    circle_pos_.x = figure_pos_.x + (circle_pos_.x - figure_pos_.x) * factor;
    circle_pos_.y = figure_pos_.y + (circle_pos_.y - figure_pos_.y) * factor;
    radius_ *= factor;
  }
}
