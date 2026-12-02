#ifndef IO_UTILS_HPP
#define IO_UTILS_HPP

#include <iostream>
#include "../common/base-types.hpp"
#include "../common/composite-shape.hpp"

namespace ketov
{
  void scaleComposite(CompositeShape &shapes, point_t anchor, double factor);

  void printShapesState(std::ostream &out, const CompositeShape &shapes);
}

#endif
