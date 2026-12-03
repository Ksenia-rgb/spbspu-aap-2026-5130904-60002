#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "shape.hpp"

namespace geometry
{
  class Triangle : public Shape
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
      const double minX = std::min({ a_.x, b_.x, c_.x });
      const double maxX = std::max({ a_.x, b_.x, c_.x });
      const double minY = std::min({ a_.y, b_.y, c_.y });
      const double maxY = std::max({ a_.y, b_.y, c_.y });

      return {
        maxX - minX,
        maxY - minY,
        { (minX + maxX) / 2.0, (minY + maxY) / 2.0 }
      };
    }

    void move(const point_t& newPos) override
    {
      const point_t currentCentroid = centroid();
      move(newPos.x - currentCentroid.x, newPos.y - currentCentroid.y);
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

      const point_t currentCentroid = centroid();
      scaleAbout(a_, currentCentroid, factor);
      scaleAbout(b_, currentCentroid, factor);
      scaleAbout(c_, currentCentroid, factor);
    }

  private:
    point_t a_;
    point_t b_;
    point_t c_;

    double areaOf() const
    {
      return 0.5 * std::abs(
        (b_.x - a_.x) * (c_.y - a_.y) -
        (c_.x - a_.x) * (b_.y - a_.y)
      );
    }

    point_t centroid() const
    {
      return {
        (a_.x + b_.x + c_.x) / 3.0,
        (a_.y + b_.y + c_.y) / 3.0
      };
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
