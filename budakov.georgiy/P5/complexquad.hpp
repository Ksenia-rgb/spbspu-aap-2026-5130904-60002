#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include "shape.hpp"
#include <stdexcept>


namespace budakov {
class Complexquad : public Shape {
  point_t p_[4];
  point_t center_;
  bool crossed_type_;

public:
  Complexquad(const point_t &p1, const point_t &p2, const point_t &p3,
              const point_t &p4);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &target) noexcept override;
  void move(double mv_x, double mv_y) noexcept override;
  void scale(double factor) override;
};
} // namespace budakov
#endif
