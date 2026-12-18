#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace merkulov {
  point_t difference(const point_t & a, const point_t & b)
  {
    return {a.x - b.x, a.y - b.y};
  }

  double cross(const point_t & a, const point_t & b)
  {
    return a.x * b.y - a.y * b.x;
  }

  bool intersect(const point_t & a, const point_t & b, const point_t & c, const point_t & d, point_t & result)
  {
    const point_t ab = difference(b, a);
    const point_t cd = difference(d, c);
    const point_t ac = difference(c, a);
    const double denominator = cross(ab, cd);
    if (denominator == 0.0) {
      return false;
    }
    const double t = cross(ac, cd) / denominator;
    const double u = cross(ac, ab) / denominator;
    if ((t > 0.0) && (t < 1.0) && (u > 0.0) && (u < 1.0)) {
      result = {a.x + t * ab.x, a.y + t * ab.y};
      return true;
    }
    return false;
  }
}

merkulov::Complexquad::Complexquad(const point_t & a, const point_t & b, const point_t & c, const point_t & d):
  vertices_{a, b, c, d},
  center_{}
{
  if (!intersect(a, b, c, d, center_) && !intersect(b, c, d, a, center_)) {
    throw std::invalid_argument("The quadrilateral must have a crossing");
  }
}

double merkulov::Complexquad::getArea() const
{
  constexpr double half = 0.5;
  double area = 0.0;
  for (std::size_t i = 0; i < 4; ++i) {
    const point_t a = difference(vertices_[i], center_);
    const point_t b = difference(vertices_[(i + 1) % 4], center_);
    area += std::abs(cross(a, b)) * half;
  }
  return area;
}

merkulov::rectangle_t merkulov::Complexquad::getFrameRect() const
{
  constexpr double half = 0.5;
  double left = vertices_[0].x;
  double right = left;
  double bottom = vertices_[0].y;
  double top = bottom;
  for (const point_t & vertex : vertices_) {
    left = std::min(left, vertex.x);
    right = std::max(right, vertex.x);
    bottom = std::min(bottom, vertex.y);
    top = std::max(top, vertex.y);
  }
  return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
}

void merkulov::Complexquad::move(const point_t & position)
{
  move(position.x - center_.x, position.y - center_.y);
}

void merkulov::Complexquad::move(double dx, double dy)
{
  for (point_t & vertex : vertices_) {
    vertex.x += dx;
    vertex.y += dy;
  }
  center_.x += dx;
  center_.y += dy;
}

void merkulov::Complexquad::scale(double factor)
{
  if (!std::isfinite(factor) || (factor <= 0.0)) {
    throw std::invalid_argument("Invalid scale factor");
  }
  for (point_t & vertex : vertices_) {
    vertex.x = center_.x + (vertex.x - center_.x) * factor;
    vertex.y = center_.y + (vertex.y - center_.y) * factor;
  }
}

merkulov::Shape * merkulov::Complexquad::clone() const
{
  return new Complexquad(*this);
}
