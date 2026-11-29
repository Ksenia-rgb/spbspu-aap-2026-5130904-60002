#include "triangle.hpp"
#include <stdexcept>

namespace yushina {
Triangle::Triangle(const point_t &p1, const point_t &p2, const point_t &p3)
    : p1_(p1), p2_(p2), p3_(p3) {
  updateCentroid();
}

void Triangle::updateCentroid() {
  pos_.x = (p1_.x + p2_.x + p3_.x) / 3.0;
  pos_.y = (p1_.y + p2_.y + p3_.y) / 3.0;
}

double Triangle::getArea() const {
  double cross =
      (p2_.x - p1_.x) * (p3_.y - p1_.y) - (p3_.x - p1_.x) * (p2_.y - p1_.y);
  if (cross < 0) {
    cross = -cross;
  }
  return 0.5 * cross;
}

rectangle_t Triangle::getFrameRect() const {
  double minX = p1_.x;
  double maxX = p1_.x;
  double minY = p1_.y;
  double maxY = p1_.y;

  if (p2_.x < minX)
    minX = p2_.x;
  if (p2_.x > maxX)
    maxX = p2_.x;
  if (p2_.y < minY)
    minY = p2_.y;
  if (p2_.y > maxY)
    maxY = p2_.y;

  if (p3_.x < minX)
    minX = p3_.x;
  if (p3_.x > maxX)
    maxX = p3_.x;
  if (p3_.y < minY)
    minY = p3_.y;
  if (p3_.y > maxY)
    maxY = p3_.y;

  rectangle_t rect;
  rect.width = maxX - minX;
  rect.height = maxY - minY;
  rect.pos.x = (minX + maxX) / 2.0;
  rect.pos.y = (minY + maxY) / 2.0;
  return rect;
}

void Triangle::move(const point_t &newPos) {
  double dx = newPos.x - pos_.x;
  double dy = newPos.y - pos_.y;
  move(dx, dy);
}

void Triangle::move(double dx, double dy) {
  p1_.x += dx;
  p1_.y += dy;
  p2_.x += dx;
  p2_.y += dy;
  p3_.x += dx;
  p3_.y += dy;
  updateCentroid();
}

void Triangle::scale(double k) {
  if (k <= 0) {
    throw std::invalid_argument("Error");
  }
  p1_.x = pos_.x + (p1_.x - pos_.x) * k;
  p1_.y = pos_.y + (p1_.y - pos_.y) * k;
  p2_.x = pos_.x + (p2_.x - pos_.x) * k;
  p2_.y = pos_.y + (p2_.y - pos_.y) * k;
  p3_.x = pos_.x + (p3_.x - pos_.x) * k;
  p3_.y = pos_.y + (p3_.y - pos_.y) * k;
}
} // namespace yushina
