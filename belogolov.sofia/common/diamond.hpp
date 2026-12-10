#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace belogolov
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t & pos, double hor_diag, double ver_diag);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & new_pos) override;
    void move(double dx, double dy) override;
    void scaleUnsafely(double factor) override;
    Shape* clone() const override;
  private:
    point_t pos_;
    double hor_diag_;
    double ver_diag_;
  };
}

#endif
