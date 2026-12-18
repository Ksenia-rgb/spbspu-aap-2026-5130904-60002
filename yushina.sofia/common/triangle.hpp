#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include <shape.hpp>

namespace yushina
{
  class Triangle: public Shape
  {
  public:
    Triangle(const point_t &p1, const point_t &p2, const point_t &p3);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &new_pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    point_t pos_;
    point_t p1_;
    point_t p2_;
    point_t p3_;

    void updateCentroid();
  };
}
#endif
