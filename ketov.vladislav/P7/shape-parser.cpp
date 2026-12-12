#include "shape-parser.hpp"
#include "../common/base-types.hpp"
#include "../common/complexquad.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"

#include <iostream>
#include <stdexcept>

namespace ketov
{
  constexpr double two = 2.0;

  Shape *readShape(const std::string &name, std::istream &in, bool &is_supported)
  {
    if (name == "RECTANGLE" || name == "TRIANGLE" || name == "COMPLEXQUAD")
    {
      is_supported = true;
      if (name == "RECTANGLE")
      {
        double x1 = 0.0;
        double y1 = 0.0;
        double x2 = 0.0;
        double y2 = 0.0;
        if (!(in >> x1 >> y1 >> x2 >> y2))
        {
          throw std::invalid_argument("Invalid argument");
        }
        in >> std::ws;
        if (!in.eof())
        {
          throw std::invalid_argument("Invalid argument");
        }

        const double width = x2 - x1;
        const double height = y2 - y1;
        const point_t pos = {(x1 + x2) / two, (y1 + y2) / two};

        return new Rectangle({width, height, pos});
        ;
      }
      else if (name == "TRIANGLE")
      {
        double x1 = 0.0;
        double y1 = 0.0;
        double x2 = 0.0;
        double y2 = 0.0;
        double x3 = 0.0;
        double y3 = 0.0;
        if (!(in >> x1 >> y1 >> x2 >> y2 >> x3 >> y3))
        {
          throw std::invalid_argument("Invalid argument");
        }
        in >> std::ws;
        if (!in.eof())
        {
          throw std::invalid_argument("Invalid argument");
        }

        return new Triangle({x1, y1}, {x2, y2}, {x3, y3});
        ;
      }
      else
      {
        double x1 = 0.0;
        double y1 = 0.0;
        double x2 = 0.0;
        double y2 = 0.0;
        double x3 = 0.0;
        double y3 = 0.0;
        double x4 = 0.0;
        double y4 = 0.0;
        if (!(in >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4))
        {
          throw std::invalid_argument("Invalid argument");
        }
        in >> std::ws;
        if (!in.eof())
        {
          throw std::invalid_argument("Invalid argument");
        }

        return new Complexquad({x1, y1}, {x2, y2}, {x3, y3}, {x4, y4});
        ;
      }
    }
    else
    {
      is_supported = false;
      return nullptr;
    }
  }
}
