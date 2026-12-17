#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "shape.hpp"

namespace geometry
{
  class Triangle: public Shape
  {
  public:
    Triangle(const point_t& a, const point_t& b, const point_t& c)
    {
      a_ = a;
      b_ = b;
      c_ = c;

      if (!isFinite(a_) || !isFinite(b_) || !isFinite(c_))
      {
        throw std::invalid_argument("Triangle: coordinates must be finite");
      }

      const double area = areaOf();

      if (!std::isfinite(area) || area <= 0.0)
      {
        throw std::invalid_argument("Triangle: vertices must not be collinear");
      }
    }

    double getArea() const override
    {
      return areaOf();
    }

    rectangle_t getFrameRect() const override
    {
      constexpr double frame_half_divisor = 2.0;
      const double min_x = std::min({a_.x, b_.x, c_.x});
      const double max_x = std::max({a_.x, b_.x, c_.x});
      const double min_y = std::min({a_.y, b_.y, c_.y});
      const double max_y = std::max({a_.y, b_.y, c_.y});

      return {
          max_x - min_x, max_y - min_y, {(min_x + max_x) / frame_half_divisor, (min_y + max_y) / frame_half_divisor}};
    }

    void move(const point_t& new_pos) override
    {
      const point_t current_centroid = centroid();
      move(new_pos.x - current_centroid.x, new_pos.y - current_centroid.y);
    }

    void move(double dx, double dy) override
    {
      shift(a_, dx, dy);
      shift(b_, dx, dy);
      shift(c_, dx, dy);
    }

    void scale(double factor) override
    {
      if (!std::isfinite(factor) || factor <= 0.0)
      {
        throw std::invalid_argument("Triangle: scale factor must be positive");
      }

      const point_t current_centroid = centroid();
      scaleAbout(a_, current_centroid, factor);
      scaleAbout(b_, current_centroid, factor);
      scaleAbout(c_, current_centroid, factor);
    }

  private:
    point_t a_;
    point_t b_;
    point_t c_;

    double areaOf() const
    {
      constexpr double area_coefficient = 0.5;
      return area_coefficient * std::abs((b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y));
    }

    point_t centroid() const
    {
      constexpr double vertex_count = 3.0;
      return {(a_.x + b_.x + c_.x) / vertex_count, (a_.y + b_.y + c_.y) / vertex_count};
    }

    static bool isFinite(const point_t& point)
    {
      return std::isfinite(point.x) && std::isfinite(point.y);
    }

    static void shift(point_t& point, double dx, double dy)
    {
      point.x += dx;
      point.y += dy;
    }

    static void scaleAbout(point_t& point, const point_t& center, double factor)
    {
      point.x = center.x + factor * (point.x - center.x);
      point.y = center.y + factor * (point.y - center.y);
    }
  };
}

#endif
