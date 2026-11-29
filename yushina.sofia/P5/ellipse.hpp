#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace yushina {
class Ellipse : public Shape {
private:
  point_t pos_;
  double radX_;
  double radY_;

public:
  Ellipse(const point_t &pos, double radX, double radY);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &newPos) override;
  void move(double dx, double dy) override;
  void scale(double k) override;
};
} // namespace yushina

#endif
