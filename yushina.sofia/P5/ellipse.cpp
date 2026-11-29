#include "ellipse.hpp"
#include <stdexcept>

namespace yushina {
namespace {
const double PI = 3.14159265358979323846;
}

Ellipse::Ellipse(const point_t &pos, double radX, double radY)
    : pos_(pos), radX_(radX), radY_(radY) {
  if (radX <= 0 || radY <= 0) {
    throw std::invalid_argument("Error");
  }
}

double Ellipse::getArea() const { return PI * radX_ * radY_; }

rectangle_t Ellipse::getFrameRect() const {
  return {radX_ * 2.0, radY_ * 2.0, pos_};
}

void Ellipse::move(const point_t &newPos) { pos_ = newPos; }

void Ellipse::move(double dx, double dy) {
  pos_.x += dx;
  pos_.y += dy;
}

void Ellipse::scale(double k) {
  if (k <= 0) {
    throw std::invalid_argument("Error");
  }
  radX_ *= k;
  radY_ *= k;
}
} // namespace yushina
