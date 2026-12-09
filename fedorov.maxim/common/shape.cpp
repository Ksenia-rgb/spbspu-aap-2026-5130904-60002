#include "shape.hpp"
#include "base-types.hpp"

#include <stdexcept>

namespace fedorov
{
  void Shape::scale(const double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Factor must be positive");
    }
    scaleUnsafely(factor);
  }
}
