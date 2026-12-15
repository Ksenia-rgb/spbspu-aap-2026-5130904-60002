#ifndef CONCAVE_HPP
#define CONCAVE_HPP
#include "shape.hpp"
#include <cstddef>

namespace ershova
{
  const std::size_t NUM = 4;
  class Concave: public Shape
  {
  public:
    Concave(point_t a, point_t b, point_t c, point_t d);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    point_t getCenter() const;
  private:
    point_t points_[NUM];
    int concave_id_;
    void findConcaveV();
    Shape* clone() const override;
  };
}
#endif
