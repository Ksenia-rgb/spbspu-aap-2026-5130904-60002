#ifndef SHAPE_FUNCTIONS_HPP
#define SHAPE_FUNCTIONS_HPP
#include "../common/composite-shape.hpp"

namespace udovichenko
{
  void printShapes(const CompositeShape &shapes);
  void isotropicScaleShapes(CompositeShape &shapes, const point_t &point, double factor);
}

#endif
