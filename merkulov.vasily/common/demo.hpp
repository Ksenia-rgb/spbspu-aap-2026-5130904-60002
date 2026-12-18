#ifndef DEMO_HPP
#define DEMO_HPP

#include <cstddef>
#include "complexquad.hpp"
#include "rectangle.hpp"
#include "square.hpp"

namespace merkulov {
  Rectangle makeRectangle();
  Square makeSquare();
  Complexquad makeQuad();
  int runDemo(Shape *const shapes[], std::size_t count);
}

#endif
