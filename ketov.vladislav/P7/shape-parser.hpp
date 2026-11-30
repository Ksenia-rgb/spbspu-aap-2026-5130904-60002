#ifndef SHAPE_PARSER_HPP
#define SHAPE_PARSER_HPP

#include <iosfwd>
#include <string>
#include "../common/shape.hpp"

namespace ketov {
  Shape *readShape(const std::string &name, std::istream &in, bool &is_supported);
}

#endif
