#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace belogolov
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t & pos, double horDiag, double verDiag);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & newPos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  private:
    point_t pos_;
    double horDiag_;
    double verDiag_;
  };
}

#endif
